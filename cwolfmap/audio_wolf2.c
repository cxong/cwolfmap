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
	int (*recvDataFunc)(char *, const int, void *);	// Return 1 to skip on first read
	void *data;
} WEMCallbackData;
static int Wolf2GetAudio(const char *path, WEMCallbackData *callbackData);

void CWAudioWolf2VswapLoad(CWVSwap *vswap, const char *path)
{
	// Pre-load all the sounds from the path
	// const int err = Wolf2GetAudio(path, )
	(void)path;
	vswap->nSounds = LASTSOUND;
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

static const char *WEM_MUSIC[] = {
	"CORNER.wem",	"DUNGEON.wem",	"GETTHEM.wem",	"HEADACHE.wem",
	"HITLWLTZ.wem", "POW.wem",		"SALUTE.wem",	"SEARCHN.wem",
	"SUSPENSE.wem", "VICTORS.wem",	"WONDERIN.wem", "FUNKYOU.wem",
	"ENDLEVEL.wem", "GOINGAFT.wem", "PREGNANT.wem", "ULTIMATE.wem",
	"NAZI_RAP.wem", "ZEROHOUR.wem", "TWELFTH.wem",	"ROSTER.wem",
	"URAHERO.wem",	"VICMARCH.wem", "PACMAN.wem"};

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
static int RecvMusicData(char* musicData, const int len, void* data)
{
	WEMMusicCallbackData *mData = data;
	*mData->data = musicData;
	*mData->len = len;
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

		err =
			wData->recvDataFunc((char *)converted, converted_len, wData->data);
	}

bail:
	free(generated_stream);
	return err;
}
