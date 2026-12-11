#include "vswap.h"

#include "byteorder.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// https://web.archive.org/web/20201206195550/http://gaarabis.free.fr/_sites/specs/wlspec_index.html
#define PATH_MAX 4096

int CWVSwapLoad(CWVSwap *vswap, const unsigned char *data, const long fsize)
{
	int err = 0;
	CWVSwapFree(vswap);

	vswap->dataLen = (size_t)fsize;
	vswap->data = malloc(vswap->dataLen);
	memcpy(vswap->data, data, vswap->dataLen);
	memcpy(&vswap->head, vswap->data, sizeof vswap->head);
	vswap->head.chunkCount = letoh16(vswap->head.chunkCount);
	vswap->head.firstSprite = letoh16(vswap->head.firstSprite);
	vswap->head.firstSound = letoh16(vswap->head.firstSound);
	vswap->chunkOffset = (uint32_t *)(vswap->data + sizeof vswap->head);
	vswap->chunkLength =
		(uint16_t *)(vswap->chunkOffset + vswap->head.chunkCount);

	// Read sounds
	// Sounds can span multiple chunks
	// Last chunk is not a sound
	for (int i = vswap->head.firstSound; i < vswap->head.chunkCount - 1; i++)
	{
		const int size = letoh16(vswap->chunkLength[i]);
		if (size != 4096)
		{
			vswap->nSounds++;
		}
	}
	vswap->sounds = calloc(vswap->nSounds, sizeof(CWVSwapSound));
	for (int i = vswap->head.firstSound, sound = 0;
		 i < vswap->head.chunkCount - 1; i++, sound++)
	{
		const uint32_t off = letoh32(vswap->chunkOffset[i]);
		uint16_t size = letoh16(vswap->chunkLength[i]);
		vswap->sounds[sound].off = off;
		vswap->sounds[sound].len = size;
		while (size == 4096)
		{
			i++;
			size = vswap->chunkLength[i];
			size = letoh16(size);
			vswap->sounds[sound].len += size;
		}
	}

	return err;
}

void CWVSwapFree(CWVSwap *vswap)
{
	free(vswap->data);
	free(vswap->sounds);
	if (vswap->raws)
	{
		for (int i = 0; i < vswap->nSounds; i++)
		{
			free(vswap->raws[i]);
		}
	}
	free(vswap->raws);
	free(vswap->lens);
	free(vswap->sampleRates);
	vswap->nSounds = 0;
	memset(vswap, 0, sizeof *vswap);
}

int CWVSwapGetNumSounds(const CWVSwap *vswap)
{
	return vswap->head.chunkCount - vswap->head.firstSound;
}
int CWVSwapGetSound(
	const CWVSwap *vswap, const int i, const char **data, size_t *len,
	int *sampleRate)
{
	if (vswap->raws)
	{
		*data = vswap->raws[i];
		*len = vswap->lens[i];
		*sampleRate = vswap->sampleRates[i];
	}
	else
	{
		*data = &vswap->data[vswap->sounds[i].off];
		*len = vswap->sounds[i].len;
	}
	return 0;
}
