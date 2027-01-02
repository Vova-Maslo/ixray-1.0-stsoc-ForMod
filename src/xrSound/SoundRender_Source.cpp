#include "stdafx.h"
#pragma hdrstop

#include "soundrender_core.h"
#include "soundrender_source.h"

CSoundRender_Source::CSoundRender_Source	()
{
	m_fMinDist		= 1.f;
	m_fMaxDist		= 300.f;
	m_fMaxAIDist	= 300.f;
	m_fBaseVolume	= 1.f;
	m_uGameType		= 0;
	fname			= 0;
    CAT.table		= 0;
	CAT.size		= 0;
}

CSoundRender_Source::~CSoundRender_Source	()
{
	unload			();
}

bool ov_error(int res)
{
    switch (res){
    case 0:				return false;
// info
    case OV_HOLE:		Msg("Vorbisfile encoutered missing or corrupt data in the bitstream. Recovery is normally automatic and this return code is for informational purposes only."); return true;
    case OV_EBADLINK:	Msg("The given link exists in the Vorbis data stream, but is not decipherable due to garbacge or corruption."); return true;
// error
    case OV_FALSE: 		Msg("Not true, or no data available"); return false;
    case OV_EREAD:		Msg("Read error while fetching compressed data for decode"); return false;
    case OV_EFAULT:		Msg("Internal inconsistency in decode state. Continuing is likely not possible."); return false;
    case OV_EIMPL:		Msg("Feature not implemented"); return false; 
    case OV_EINVAL:		Msg("Either an invalid argument, or incompletely initialized argument passed to libvorbisfile call"); return false;
    case OV_ENOTVORBIS:	Msg("The given file/data was not recognized as Ogg Vorbis data."); return false;
    case OV_EBADHEADER:	Msg("The file/data is apparently an Ogg Vorbis stream, but contains a corrupted or undecipherable header."); return false;
    case OV_EVERSION:	Msg("The bitstream format revision of the given stream is not supported."); return false;
    case OV_ENOSEEK:	Msg("The given stream is not seekable"); return false;
    }
    return false;
}

void CSoundRender_Source::i_decompress_fr(OggVorbis_File* ovf, char* _dest, u32 left)
{
	// IX-Ray: output is mono; multichannel input is downmixed
	// by averaging channels (was: interleaved write with a
	// wrong stride, corrupting stereo sources).
	float **pcm;
	int		val;
	long	channels	= ov_info(ovf,-1)->channels;
	int		dummy;
	short*	buffer		= (short*)_dest;
	left				/= 2; // mono output samples wanted
	while (left){
		int samples		= ov_read_float	(ovf,&pcm,left,&dummy);
		if (samples>0){
			for(int j=0;j<samples;j++) {
				float sum	= 0.f;
				for(int i=0;i<channels;i++)	sum	+= pcm[i][j];
				val			= iFloor(sum/float(channels)*32768.f);
				if(val>32767)val=32767;
				else if(val<-32768)val=-32768;
				*buffer++	= short(val);
			}
			left		-= samples;
		}else{
			if (ov_error(samples)) continue; else break;
		};
	}
}

void CSoundRender_Source::i_decompress_hr(OggVorbis_File* ovf, char* _dest, u32 left)
{
	// IX-Ray: 44.1k -> 22k by averaging sample pairs, plus
	// channel downmix to mono (see i_decompress_fr).
	float **pcm;
	int		val;
	long	channels	= ov_info(ovf,-1)->channels;
	int		dummy;
	short*	buffer		= (short*)_dest;
	long	frames_left	= long(left/2)*2; // source frames to read
	while (frames_left>0){
		int samples		= ov_read_float	(ovf,&pcm,frames_left,&dummy);
		if (samples>0){
			for(int j=0;j<samples/2;j++) {
				float sum	= 0.f;
				for(int i=0;i<channels;i++)	sum	+= (pcm[i][j*2]+pcm[i][j*2+1]);
				val			= iFloor(sum*0.5f/float(channels)*32768.f);
				if(val>32767)val=32767;
				else if(val<-32768)val=-32768;
				*buffer++	= short(val);
			}
			frames_left	-= samples;
		}else{
			if (ov_error(samples)) continue; else break;
		};
	}
}
/*/

	int					dummy;
	while (left){
		int ret			= ov_read	(ovf,_dest,left,0,2,1,&dummy);
//	    Msg	("Read: %d, Pos: %d",ret,(int)ov_pcm_tell(ovf));
        if (ret==0){
//        	Log("EOF",left);
        	break;                         
        }else if (ret>0){
            left		-= ret;
            _dest		+= ret;
		}else{
#ifdef DEBUG        
			switch (ret){
// info
			case OV_HOLE:		Msg("Vorbisfile encoutered missing or corrupt data in the bitstream. Recovery is normally automatic and this return code is for informational purposes only."); continue;
			case OV_EBADLINK:	Msg("The given link exists in the Vorbis data stream, but is not decipherable due to garbacge or corruption."); continue;
// error
			case OV_FALSE: 		Msg("Not true, or no data available"); break;
			case OV_EREAD:		Msg("Read error while fetching compressed data for decode"); break;
			case OV_EFAULT:		Msg("Internal inconsistency in decode state. Continuing is likely not possible."); break;
			case OV_EIMPL:		Msg("Feature not implemented"); break; 
			case OV_EINVAL:		Msg("Either an invalid argument, or incompletely initialized argument passed to libvorbisfile call"); break;
			case OV_ENOTVORBIS:	Msg("The given file/data was not recognized as Ogg Vorbis data."); break;
			case OV_EBADHEADER:	Msg("The file/data is apparently an Ogg Vorbis stream, but contains a corrupted or undecipherable header."); break;
			case OV_EVERSION:	Msg("The bitstream format revision of the given stream is not supported."); break;
			case OV_ENOSEEK:	Msg("The given stream is not seekable"); break;
			}
#endif
            Memory.mem_fill		(_dest,0,left);
            left		= 0;
		}
	}
//*/

