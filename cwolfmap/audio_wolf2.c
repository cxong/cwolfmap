#include "audio_wolf2.h"

#include <stdlib.h>

#include "audiowolf2.h"
#include "idcl/idcl.h"
#ifdef _MSC_VER
#pragma warning(disable : 4057)
#pragma warning(disable : 4244)
#pragma warning(disable : 4245)
#pragma warning(disable : 4456)
#pragma warning(disable : 4457)
#pragma warning(disable : 4701)
#endif
#include "stb_vorbis.c"
#include "wwiser/ww2ogg/packed_codebooks_aoTuV_603.h"
#include "wwiser/ww2ogg/wwriff.h"
#include "wwiser/wwiser.h"

#ifndef PATH_MAX
#define PATH_MAX 4096
#endif

static const char *WEM_MUSIC[] = {
	"CORNER.wem",	"DUNGEON.wem",	"GETTHEM.wem",	"HEADACHE.wem",
	"HITLWLTZ.wem", "POW.wem",		"SALUTE.wem",	"SEARCHN.wem",
	"SUSPENSE.wem", "VICTORS.wem",	"WONDERIN.wem", "FUNKYOU.wem",
	"ENDLEVEL.wem", "GOINGAFT.wem", "PREGNANT.wem", "ULTIMATE.wem",
	"NAZI_RAP.wem", "ZEROHOUR.wem", "TWELFTH.wem",	"ROSTER.wem",
	"URAHERO.wem",	"VICMARCH.wem", "PACMAN.wem"};

static const char *WEM_SFX[] = {
	"DSHITWAL.wem",	 // HITWALLSND
	"DSSLCTWN.wem",	 // SELECTWPNSND
	"DSSLCTIT.wem",	 // SELECTITEMSND
	"DSHARTBT.wem",	 // HEARTBEATSND
	"DSMVGUN2.wem",	 // MOVEGUN2SND
	"DSMVGUN1.wem",	 // MOVEGUN1SND
	"DSNOWAY.wem",	 // NOWAYSND
	"DSNAZIHT.wem",	 // NAZIHITPLAYERSND
	"DSSCBATK.wem",	 // SCHABBSTHROWSND
	"DSPLDETH.wem",	 // PLAYERDEATHSND,	  // 9
	"DSDOGDTH.wem",	 // DOGDEATHSND,	  // 10
	"DSCGUN.wem",	 // ATKGATLINGSND,	  // 11
	"DSGETKEY.wem",	 // GETKEYSND,		  // 12
	"DSNOITEM.wem",	 // NOITEMSND,		  // 13
	"DSWALK1.wem",	 // WALK1SND,		  // 14
	"DSWALK2.wem",	 // WALK2SND,		  // 15
	"DSPLPAIN.wem",	 // TAKEDAMAGESND,	  // 16
	"DSGMOVER.wem",	 // GAMEOVERSND,	  // 17
	"DSDROPN.wem",	 // OPENDOORSND,	  // 18
	"DSDRCLS.wem",	 // CLOSEDOORSND,	  // 19
	"DSNOTIN.wem",	 // DONOTHINGSND,	  // 20
	"DSGRDSIT.wem",	 // HALTSND,		  // 21
	"DSGDDTH2.wem",	 // DEATHSCREAM2SND,  // 22
	"DSKNFSWG.wem",	 // ATKKNIFESND,	  // 23
	"DSPISTOL.wem",	 // ATKPISTOLSND,	  // 24
	"DSGDDTH3.wem",	 // DEATHSCREAM3SND,  // 25
	"DSMGUN.wem",	 // ATKMACHINEGUNSND, // 26
	"DSNAZIPAI.wem", // HITENEMYSND,	  // 27
	"DSSHTDOR.wem",	 // SHOOTDOORSND,	  // 28
	"DSGDDTH1.wem",	 // DEATHSCREAM1SND,  // 29
	"DSMGUNUP.wem",	 // GETMACHINESND,	  // 30
	"DSAMMOUP.wem",	 // GETAMMOSND,		  // 31
	"DSSELECT.wem",	 // SHOOTSND,		  // 32
	"DSFOODUP.wem",	 // HEALTH1SND,		  // 33
	"DSMEDIUP.wem",	 // HEALTH2SND,		  // 34
	"DSBONUS1.wem",	 // BONUS1SND,		  // 35
	"DSBONUS2.wem",	 // BONUS2SND,		  // 36
	"DSBONUS3.wem",	 // BONUS3SND,		  // 37
	"DSCGUNUP.wem",	 // GETGATLINGSND,	  // 38
	"DSESCPRS.wem",	 // ESCPRESSEDSND,	  // 39
	"DSSWITCH.wem",	 // LEVELDONESND,	  // 40
	"DSDOGSIT.wem",	 // DOGBARKSND,		  // 41
	"DSENDBN1.wem",	 // ENDBONUS1SND,	  // 42
	"DSENDBN2.wem",	 // ENDBONUS2SND,	  // 43
	"DSBNS1UP.wem",	 // BONUS1UPSND,	  // 44
	"DSBONUS4.wem",	 // BONUS4SND,		  // 45
	"DSPSHWAL.wem",	 // PUSHWALLSND,	  // 46
	"DSNOBNS.wem",	 // NOBONUSSND,		  // 47
	"DSPRC100.wem",	 // PERCENT100SND,	  // 48
	"DSBOSSIT.wem",	 // BOSSACTIVESND,	  // 49
	"DSBOSSI2.wem",	 // MUTTISND,		  // 50
	"DSSSSIT.wem",	 // SCHUTZADSND,	  // 51
	"DSMUTDTH.wem",	 // AHHHGSND,		  // 52
	"DSHITSHI.wem",	 // DIESND,			  // 53
	"DSHITDTH.wem",	 // EVASND,			  // 54
	"DSHANSIT.wem",	 // GUTENTAGSND,	  // 55
	"DSSSDTH.wem",	 // LEBENSND,		  // 56
	"DSHANDTH.wem",	 // SCHEISTSND,		  // 57
	"DSGRDFIR.wem",	 // NAZIFIRESND,	  // 58
	"DSBOSSFR.wem",	 // BOSSFIRESND,	  // 59
	"DSSSFIRE.wem",	 // SSFIRESND,		  // 60
	"DSSLURPE.wem",	 // SLURPIESND,		  // 61
	"DSFAKSIT.wem",	 // TOT_HUNDSND,	  // 62
	"DSSCBDTH.wem",	 // MEINGOTTSND,	  // 63
	"DSSCBSIT.wem",	 // SCHABBSHASND,	  // 64
	"DSHITSIT.wem",	 // HITLERHASND,	  // 65
	"DSOFFSIT.wem",	 // SPIONSND,		  // 66
	"DSOFFDTH.wem",	 // NEINSOVASSND,	  // 67
	"DSDOGATK.wem",	 // DOGATTACKSND,	  // 68
	"DSFAKFIR.wem",	 // FLAMETHROWERSND,  // 69
	"DSMCHSTP.wem",	 // MECHSTEPSND,	  // 70
	"DSGOOB.wem",	 // GOOBSSND,		  // 71
	"DSYEAH.wem",	 // YEAHSND,		  // 72
	"DSGDDTH4.wem",	 // DEATHSCREAM4SND, // 73
	"DSGDDTH5.wem",	 // DEATHSCREAM5SND, // 74
	"DSGDDTH6.wem",	 // DEATHSCREAM6SND, // 75
	"DSGDDTH7.wem",	 // DEATHSCREAM7SND, // 76
	"DSGDDTH8.wem",	 // DEATHSCREAM8SND, // 77
	"DSFAKDTH.wem",	 // DEATHSCREAM9SND, (actually fake hitler death) // 78
	"DSOTODTH.wem",	 // DONNERSND,		 // 79
	"DSOTOSIT.wem",	 // EINESND,		 // 80
	"DSFATSIT.wem",	 // ERLAUBENSND,	 // 81
	"DSGRTSIT.wem",	 // KEINSND,		 // 82
	"DSGRTDTH.wem",	 // MEINSND,		 // 83
	"DSFATDTH.wem",	 // ROSESND,		 // 84
	"DSRLAUNC.wem",	 // MISSILEFIRESND,	 // 85
	"DSBAREXP.wem",	 // MISSILEHITSND,	 // 86
};

void CWAudioWolf2LoadAudioT(CWAudio *audio)
{
	audio->nSound = 0;
	audio->nMusic = LASTMUSIC;
	audio->startAdlibSounds = 0;
	audio->startMusic = 0;
}

typedef struct
{
	bool (*readFilenameFunc)(const char *, void *);
	int (*recvDataFunc)(
		char *, const int, const int,
		void *); // Return 1 to skip on first read
	void *data;
} WEMCallbackData;
static int Wolf2GetAudio(const char *path, WEMCallbackData *callbackData);

typedef struct
{
	int idx;
	char *datas[LASTSOUND];
	int lens[LASTSOUND];
	int sampleRates[LASTSOUND];
} WEMSFXCallbackData;

static bool ReadSFXFilename(const char *filename, void *data)
{
	// SFX all start with "DS"
	if (strncmp(filename, "DS", 2) != 0)
	{
		return false;
	}
	WEMSFXCallbackData *sData = data;
	sData->idx = -1;
	for (int i = 0; i < LASTSOUND; i++)
	{
		if (strcmp(WEM_SFX[i], filename) == 0)
		{
			sData->idx = i;
			break;
		}
	}
	if (sData->idx == -1)
	{
		// Unknown sound
		printf("SFX unknown %s\n", filename);
		return false;
	}
	// Sometimes SFX repeats
	if (sData->lens[sData->idx] > 0)
	{
		return false;
	}
	return true;
}
static int RecvSFXData(
	char *sfxData, const int len, const int sampleRate, void *data)
{
	WEMSFXCallbackData *sData = data;
	sData->datas[sData->idx] = sfxData;
	sData->lens[sData->idx] = len;
	sData->sampleRates[sData->idx] = sampleRate;
	return 0;
}

void CWAudioWolf2VswapLoad(CWVSwap *vswap, const char *path)
{
	// Pre-load all the sounds from the path
	WEMSFXCallbackData sData;
	memset(&sData, 0, sizeof sData);
	WEMCallbackData wData;
	wData.readFilenameFunc = ReadSFXFilename;
	wData.recvDataFunc = RecvSFXData;
	wData.data = &sData;

	Wolf2GetAudio(path, &wData);
	vswap->nSounds = LASTSOUND;
	vswap->sounds = calloc(vswap->nSounds, sizeof(CWVSwapSound));
	vswap->raws = calloc(vswap->nSounds, sizeof(char *));
	vswap->lens = calloc(vswap->nSounds, sizeof(size_t));
	vswap->sampleRates = calloc(vswap->nSounds, sizeof(int));
	for (int i = 0; i < vswap->nSounds; i++)
	{
		vswap->lens[i] = sData.lens[i];
		if (sData.lens[i] > 0)
		{
			vswap->raws[i] = sData.datas[i];
		}
		vswap->sampleRates[i] = sData.sampleRates[i];
	}
}

static const musicnames songs[] = {
	//
	// Episode One
	//
	GETTHEM_MUS, SEARCHN_MUS, POW_MUS, SUSPENSE_MUS, GETTHEM_MUS, SEARCHN_MUS,
	POW_MUS, SUSPENSE_MUS,

	VICMARCH_MUS, // Boss level
	CORNER_MUS,	  // Secret level

	//
	// Episode Two
	//
	VICTORS_MUS, PREGNANT_MUS, GOINGAFT_MUS, HEADACHE_MUS, VICTORS_MUS,
	PREGNANT_MUS, HEADACHE_MUS, GOINGAFT_MUS,

	VICMARCH_MUS, // Boss level
	DUNGEON_MUS,  // Secret level

	//
	// Episode Three
	//
	VICMARCH_MUS, NAZI_RAP_MUS, TWELFTH_MUS, ZEROHOUR_MUS, VICMARCH_MUS,
	NAZI_RAP_MUS, TWELFTH_MUS, ZEROHOUR_MUS,

	ULTIMATE_MUS, // Boss level
	PACMAN_MUS,	  // Secret level

	//
	// Episode Four
	//
	GETTHEM_MUS, SEARCHN_MUS, POW_MUS, SUSPENSE_MUS, GETTHEM_MUS, SEARCHN_MUS,
	POW_MUS, SUSPENSE_MUS,

	VICMARCH_MUS, // Boss level
	CORNER_MUS,	  // Secret level

	//
	// Episode Five
	//
	VICTORS_MUS, PREGNANT_MUS, GOINGAFT_MUS, HEADACHE_MUS, VICTORS_MUS,
	PREGNANT_MUS, HEADACHE_MUS, GOINGAFT_MUS,

	VICMARCH_MUS, // Boss level
	DUNGEON_MUS,  // Secret level

	//
	// Episode Six
	//
	VICMARCH_MUS, NAZI_RAP_MUS, TWELFTH_MUS, ZEROHOUR_MUS, VICMARCH_MUS,
	NAZI_RAP_MUS, TWELFTH_MUS, ZEROHOUR_MUS,

	ULTIMATE_MUS, // Boss level
	FUNKYOU_MUS	  // Secret level
};
int CWAudioWolf2GetLevelMusic(const int level)
{
	return songs[level];
}

int CWAudioWolf2GetSong(const CWSongType song)
{
	switch (song)
	{
	case SONG_INTRO:
		return HITLWLTZ_MUS;
	case SONG_MENU:
		return WONDERIN_MUS;
	case SONG_END:
		return ENDLEVEL_MUS;
	case SONG_ROSTER:
		return ROSTER_MUS;
	case SONG_VICTORY:
		return URAHERO_MUS;
	}
	return -1;
}

static int wemCallback(const WWiseSound *ws, void *data);

int CWAudioWolf2LoadAudio(CWAudio *audio, const char *path)
{
	// Just save the path
	free(audio->path);
	audio->path = strdup(path);
	return 0;
}

static void FreeLumps(FileLump *lumps, const int numLumps)
{
	if (lumps)
	{
		for (int i = 0; i < numLumps; ++i)
		{
			const FileLump *lump = &lumps[i];
			free(lump->data);
		}
	}
	free(lumps);
}

typedef struct
{
	const char *target;
	char **data;
	size_t *len;
} WEMMusicCallbackData;

static bool ReadMusicFilename(const char *filename, void *data)
{
	WEMMusicCallbackData *mData = data;
	return strcmp(filename, mData->target) == 0;
}
static int RecvMusicData(
	char *musicData, const int len, const int sampleRate, void *data)
{
	WEMMusicCallbackData *mData = data;
	*mData->data = musicData;
	*mData->len = len;
	(void)sampleRate;
	return 1;
}

int CWAudioWolf2GetMusic(
	CWAudio *audio, const int idx, char **data, size_t *len)
{
	if (idx < 0 || idx >= LASTMUSIC)
	{
		return 1;
	}
	WEMMusicCallbackData mData;
	mData.target = WEM_MUSIC[idx];
	mData.data = data;
	mData.len = len;
	WEMCallbackData wData;
	wData.readFilenameFunc = ReadMusicFilename;
	wData.recvDataFunc = RecvMusicData;
	wData.data = &mData;

	const int err = Wolf2GetAudio(audio->path, &wData);
	if (err < 1)
	{
		return err;
	}
	return 0;
}

static int Wolf2GetAudio(const char *path, WEMCallbackData *callbackData)
{
	int err = 0;
	char pathBuf[PATH_MAX];
	FileLump *lumps = NULL;
	int numLumps;

	// 1. Read soundbanks via idcl
	// sound/soundbanks/pc/sound.pack contains sb_wolfstone.bnk
	snprintf(
		pathBuf, sizeof(pathBuf), "%s/base/sound/soundbanks/pc/sound.pack",
		path);
	if (LoadWolf2Lumps(pathBuf, &lumps, &numLumps) != 0)
	{
		fprintf(stderr, "Error loading lumps %s\n", pathBuf);
		err = -1;
		goto bail;
	}
	for (int i = 0; i < numLumps; ++i)
	{
		const FileLump *lump = &lumps[i];
		if (strcmp(lump->name, "sb_wolfstone.bnk") == 0)
		{
			int found = WWiseLoadSoundbank(
				lump->data, lump->size, wemCallback, callbackData);
			if (found < 0)
			{
				fprintf(stderr, "Failed to read soundbank %s\n", pathBuf);
				err = -1;
				goto bail;
			}
			if (found == 1)
			{
				goto bail;
			}
		}
	}
	FreeLumps(lumps, numLumps);
	lumps = NULL;
	numLumps = 0;

	// patch_1_english(us).pack contains sb_vo_wolfstone.bnk (need to read
	// english(us).pack and patch_\d_english(us).pack)
	for (int i = 0;; i++)
	{
		if (i == 0)
		{
			snprintf(
				pathBuf, sizeof(pathBuf),
				"%s/base/sound/soundbanks/pc/english(us).pack", path);
		}
		else
		{

			snprintf(
				pathBuf, sizeof(pathBuf),
				"%s/base/sound/soundbanks/pc/patch_%d_english(us).pack", path,
				i);
		}
		if (LoadWolf2Lumps(pathBuf, &lumps, &numLumps) != 0)
		{
			break;
		}
		for (int j = 0; j < numLumps; ++j)
		{
			const FileLump *lump = &lumps[j];
			if (strcmp(lump->name, "sb_vo_wolfstone.bnk") == 0)
			{
				int found = WWiseLoadSoundbank(
					lump->data, lump->size, wemCallback, callbackData);
				if (found < 0)
				{
					fprintf(stderr, "Failed to read soundbank %s\n", pathBuf);
					err = -1;
					goto bail;
				}
				if (found == 1)
				{
					goto bail;
				}
			}
		}
		FreeLumps(lumps, numLumps);
		lumps = NULL;
		numLumps = 0;
	}

bail:
	FreeLumps(lumps, numLumps);
	return err;
}

// 2. Convert soundbanks to wem using wwiser
static int wemCallback(const WWiseSound *ws, void *data)
{
	char *generated_stream = NULL;
	// 3. Convert wem to ogg using ww2ogg
	int err = 0;
	WEMCallbackData *wData = data;
	if (wData->readFilenameFunc(ws->filename, wData->data))
	{
		Wwise_RIFF_Vorbis decoder;
		err = Wwise_RIFF_Vorbis_init(
			&decoder, (char *)ws->data, ws->length, packed_codebooks_aoTuV_603,
			sizeof(packed_codebooks_aoTuV_603), false, false,
			kNoForcePacketFormat);
		if (err != 0)
		{
			fprintf(stderr, "Failed to read headers: %d\n", err);
			err = -1;
			goto bail;
		}

		long stream_length;
		generated_stream =
			Wwise_RIFF_Vorbis_generate_ogg(&decoder, &stream_length);
		if (!generated_stream)
		{
			fprintf(stderr, "Failed to generate Ogg stream\n");
			err = -1;
			goto bail;
		}

		// 4. Apply gain to music
		int channels;
		int sample_rate;
		short *samples = NULL;
		const int sample_count = stb_vorbis_decode_memory(
			generated_stream, (int)stream_length, &channels, &sample_rate,
			&samples);
		if (sample_count <= 0)
		{
			fprintf(stderr, "Failed to decode ogg stream\n");
			err = -1;
			goto bail;
		}

		// Apply basic bass boost
		int vprevs[4];
		memset(vprevs, 0, sizeof vprevs);
		for (int i = 0; i < sample_count; i++)
		{
			int vsum = 0;
			for (int j = 1; j < 4; j++)
			{
				vsum += vprevs[j];
				vprevs[j - 1] = vprevs[j];
			}
			const int vavg = (vsum + samples[i]) / 4;
			vprevs[3] = samples[i];
			int v = (int)((samples[i] + vavg * 4.0f) * 3.0f);
			if (v > 32767)
				v = 32767;
			else if (v < -32768)
				v = -32768;
			samples[i] = (short)v;
		}

		// Convert audio format to match - just double the channels
		const int converted_len = sample_count * 2 * sizeof(short);
		short *converted = malloc(converted_len);
		for (int i = 0; i < sample_count; i++)
		{
			converted[i * 2] = converted[i * 2 + 1] = samples[i];
		}
		free(samples);

		err = wData->recvDataFunc(
			(char *)converted, converted_len, sample_rate, wData->data);
	}

bail:
	free(generated_stream);
	return err;
}
