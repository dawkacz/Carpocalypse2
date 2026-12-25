#include "../include/s3/internal/sample.h"

#include "../include/s3/internal/audio.h"
#include "resource.h"

#include "platform.h"

#include <brender/brender.h>
#include "carpocalypse2_types.h"

#include "c2_fn.h"
#include "c2_string.h"


// GLOBAL: CARMA2_HW 0x006b2c88
int gS3_low_memory_mode;

// GLOBAL: CARMA2_HW 0x007a05a0
tS3_error_codes gS3_last_error;

// GLOBAL: CARMA2_HW 0x007a05c0
char gS3_sound_dirname[256];

#ifdef CARPOCALYPSE2_MATCHING
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern int C2_HOOK_FASTCALL PDS3UpdateChannelFrequency(tS3_channel* pChannel);
extern int C2_HOOK_FASTCALL PDS3UpdateChannelVolume(tS3_channel* pChannel);
extern tS3_state gS3_state;
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern C2_NORETURN void C2_HOOK_CDECL BrFailure();
extern void C2_HOOK_FASTCALL PDExtractFilename(char* pDest, const char* pPath);
extern void* C2_HOOK_FASTCALL S3BufferWav(const char* pPath, tS3_buffer_desc* pBuffer_desc);
extern tS3_descriptor* C2_HOOK_FASTCALL S3GetDescriptorByID(int pSample_id);
extern int C2_HOOK_FASTCALL S3GetFileSize(FILE *pF);
extern void* C2_HOOK_FASTCALL S3MemAllocate(br_size_t size, br_uint_8 type);
extern void C2_HOOK_FASTCALL S3MemFree(void* p);
extern FILE* C2_HOOK_FASTCALL S3_low_memory_fopen(const char* pPath, const char* pMode);
extern int gS3_CDA_enabled;
extern int gS3_enabled;
extern char gS3_path_separator[2];
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern char gPD_S3_direct_sound[];
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern char gData_00673644[];
extern char gData_00673650[];
extern char gData_00673654[];
extern char gFloat_0067359c[];
extern char gFloat_00673630[];
extern char gFloat_00673658[];
extern char gString_00673648[];
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern char gMatchData_00673644[];
extern char gMatchData_00673650[];
extern char gMatchData_00673654[];
extern char gMatchFloat_0067359c[];
extern char gMatchFloat_00673630[];
extern char gMatchFloat_00673658[];
extern char gMatchString_00673648[];
#endif
// FUNCTION: CARMA2_HW 0x005687ff
tS3_buffer_desc* C2_HOOK_FASTCALL S3GetBufferDescription(int pSample_id) {
    tS3_descriptor* descriptor;

    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tS3_descriptor, buffer_description, 0x40);

    if (!gS3_enabled || (descriptor = S3GetDescriptorByID(pSample_id)) == NULL) {
        return NULL;
    }
    return descriptor->buffer_description;
}

#ifdef C2_USE_ASM
#include "asm/s3/src/sample/00568830_S3LoadSample.c"
#else
// FUNCTION: CARMA2_C 0x00568830
tS3_error_codes C2_HOOK_FASTCALL S3LoadSample(int pSample_id) {
    tS3_descriptor* descriptor;
    char path[512];
    tS3_buffer_desc* buffer_description;

    if (gS3_enabled) {
        descriptor = S3GetDescriptorByID(pSample_id);
        if (descriptor == NULL) {
            return eS3_error_bad_id;
        }
        if (descriptor->type == 0) {
            if (descriptor->buffer_description != NULL) {
                return eS3_error_none;
            }
            path[0] = '\0';
            strcpy(path, descriptor->path);

            C2_HOOK_BUG_ON(sizeof(tS3_buffer_desc) != 0x18);

            buffer_description = S3MemAllocate(sizeof(tS3_buffer_desc), kMem_S3_sound_header);
            if (buffer_description == NULL) {
                return eS3_error_memory;
            }
            memset(buffer_description, 0, sizeof(*buffer_description));
            descriptor->pd_handle = S3BufferWav(path, buffer_description);
            if (descriptor->pd_handle == NULL) {
                BrFailure("Cound not load sample:%s", path);
                S3MemFree(buffer_description);
                return gS3_last_error;
            }
            descriptor->effects_enabled = 0;
            descriptor->buffer_description = buffer_description;
        }
    }
    return eS3_error_none;
}
#endif

#ifdef C2_USE_ASM
#include "asm/s3/src/sample/00565a3d_S3GetDescriptorByID.c"
#else
// FUNCTION: CARMA2_C 0x00565a3d
tS3_descriptor* C2_HOOK_FASTCALL S3GetDescriptorByID(int pSample_id) {
    tS3_descriptor *desc;

    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tS3_descriptor, sample_id, 0x0);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tS3_descriptor, next, 0x2c);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tS3_descriptor, low_memory_alternative, 0x3c);

    for (desc = gS3_state.descriptors; desc != NULL; desc = desc->next) {
        if (desc->sample_id == pSample_id) {
            if (desc->low_memory_alternative >= 0) {
                return S3GetDescriptorByID(desc->low_memory_alternative);
            }
            return desc;
        }
    }
    return NULL;
}
#endif

// FUNCTION: CARMA2_HW 0x00565b34
void C2_HOOK_CDECL s3_debug_disable_sound(void) {
}

// FUNCTION: CARMA2_HW 0x00565b39
void C2_HOOK_CDECL s3_debug_init(void) {
    tPath_name path;
    int result;

    (void) path;
    (void) result;
}

// FUNCTION: CARMA2_HW 0x00565b46
void C2_HOOK_CDECL s3_dprintf(const char* pFormat, ...) {
}

#ifdef C2_USE_ASM
#include "asm/s3/src/sample/00568ee0_S3CheckWavHeader.c"
#else
// FUNCTION: CARMA2_C 0x00568ee0
int C2_HOOK_FASTCALL S3CheckWavHeader(tS3_wav_file* pWav_buffer, tS3_wav_chunk_info_header** pWav_format_info_header, void** pSamples, int* pSample_size) {
    void* chunk_start;
    void* file_end;

    if (pWav_format_info_header != NULL) {
        *pWav_format_info_header = NULL;
    }
    if (pSamples != NULL) {
        *pSamples = NULL;
    }
    if (pSample_size != NULL) {
        *pSample_size = 0;
    }
    if (strncmp(pWav_buffer->riff_header.magic, "RIFF", 4) != 0 || strncmp(pWav_buffer->wave_magic, "WAVE", 4) != 0) {
        return 0;
    }
    file_end = (br_uint_8*)pWav_buffer->wave_magic + pWav_buffer->riff_header.chunk_size;
    chunk_start = &pWav_buffer->fmt_chunk;
    while (chunk_start < file_end) {
        tS3_riff_chunk_header* chunk_header = chunk_start;
        if (strncmp(chunk_header->magic, "fmt ", 4) == 0) {
            tS3_riff_fmt_chunk* fmt_chunk = chunk_start;
            if (pWav_format_info_header != NULL && *pWav_format_info_header == NULL) {
                C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tS3_wav_chunk_info_header, bits_per_sample, 0xe);
                if (chunk_header->chunk_size < offsetof(tS3_wav_chunk_info_header, bits_per_sample)) {
                    return 0;
                }
                *pWav_format_info_header = &fmt_chunk->wav_info_header;
                if ((pSamples == NULL || *pSamples != NULL) && (pSample_size == NULL || *pSample_size != 0)) {
                    return 1;
                }
            }
        } else if (strncmp(chunk_header->magic, "data", 4) == 0) {
            tS3_riff_data_chunk* data_chunk = chunk_start;
            if ((pSamples != NULL && *pSamples == NULL) || (pSample_size != NULL && *pSample_size == 0)) {
                if (pSamples != NULL) {
                    *pSamples = data_chunk->data;
                }
                if (pSample_size != NULL) {
                    *pSample_size = data_chunk->header.chunk_size;
                }
                if (pWav_format_info_header == NULL || *pWav_format_info_header != NULL) {
                    return 1;
                }
            }
        }
        chunk_start = (br_uint_8*)&chunk_header[1] + chunk_header->chunk_size;
    }
    return 0;
}
#endif

#ifdef C2_USE_ASM
#include "asm/s3/src/sample/0056907c_S3BufferWav.c"
#else
// FUNCTION: CARMA2_C 0x0056907c
void* C2_HOOK_FASTCALL S3BufferWav(const char* pPath, tS3_buffer_desc* pBuffer_desc) {
    char wav_path[512];
    FILE* f;
    int file_size;
    tS3_wav_info wav_info;
    tS3_wav_file* wav_buffer;
    void* pd_handle;

    if (gS3_low_memory_mode) {
        sprintf(wav_path, "DATA%sSOUND%s%s", gS3_path_separator, gS3_path_separator, pPath);
        f = S3_low_memory_fopen(wav_path, "rb");
    } else {
        if (gS3_sound_dirname[0] != '\0') {
            char filename[512];

            PDExtractFilename(filename, pPath);
            sprintf(wav_path, "%s\\%s", gS3_sound_dirname, filename);
            f = fopen(wav_path, "rb");
        } else {
            f = fopen(pPath, "rb");
        }
    }
    if (f == NULL) {
        gS3_last_error = eS3_error_readfile;
        return NULL;
    }
    file_size = S3GetFileSize(f);
    if (file_size == 0) {
        fclose(f);
        gS3_last_error = eS3_error_readfile;
        return NULL;
    }
    wav_buffer = S3MemAllocate(file_size, kMem_S3_Windows_95_load_WAV_file);
    if (wav_buffer == NULL) {
        fclose(f);
        gS3_last_error = eS3_error_memory;
        return NULL;
    }
    fread(wav_buffer, 1, file_size, f);
    fclose(f);

    C2_HOOK_BUG_ON(sizeof(tS3_wav_info) != 0xc);

    memset(&wav_info, 0, sizeof(tS3_wav_info));
    if (!S3CheckWavHeader(wav_buffer, &wav_info.wav_info_header, &wav_info.samples, &wav_info.sample_size)) {
        gS3_last_error = eS3_error_readfile;
        s3_dprintf("ERROR: .WAV file '%s'is crap", wav_path);
        return NULL;
    }
    pBuffer_desc->field_0x14 = 0;
    pBuffer_desc->field_0x10 = 0;
    pBuffer_desc->sample_size = wav_info.sample_size;
    pBuffer_desc->sample_rate = wav_info.wav_info_header->sample_rate;
    pBuffer_desc->bytes_per_second = wav_info.wav_info_header->avg_bytes_per_second;
    pBuffer_desc->count_channels = wav_info.wav_info_header->number_of_channels;
    pd_handle = PDS3CreateSoundBuffer(&wav_info, wav_buffer);
    if (pd_handle != NULL) {
        /* FIXME: unconditionally free wav buffer */
        S3MemFree(wav_buffer);
    }
    return pd_handle;
}
#endif

// FUNCTION: CARMA2_HW 0x00564e5e
int C2_HOOK_FASTCALL FUN_00564e5e(int pSample_id) {
    struct {
        tS3_descriptor* descriptor;
        tS3_buffer_desc* buffer_description;
    } volatile locals;

    locals.descriptor = S3GetDescriptorByID(pSample_id);
    if (locals.descriptor == NULL) {
        return 0;
    }
    locals.buffer_description = locals.descriptor->buffer_description;
    return locals.buffer_description->sample_size * 1000 / locals.buffer_description->sample_rate;
}

/* Plays the sound on its DirectSound buffer, by the numbers of the functions in the buffer's function table: 12 is Play,
 * 13 is SetCurrentPosition. Visual C++ 5 places the variables on the stack by their names, and with these names they
 * are where the original has them. */
// FUNCTION: CARMA2_HW 0x00569865
int C2_HOOK_FASTCALL C2_FN(S3PlaySample)(tS3_channel* pChannel, tS3_descriptor* pDescriptor) {
    int status;
    void* sound_buffer;
    int dwFlags;

    (void)pDescriptor;
    status = 0;
    dwFlags = 0;
    if (pChannel->descriptor != NULL && pChannel->descriptor->type == pChannel->type) {
        sound_buffer = pChannel->descriptor->pd_handle;
        if (sound_buffer != NULL) {
            if (pChannel->repetitions == 0) {
                dwFlags = 1;
            }
            ((int (C2_HOOK_STDCALL *)(void*, unsigned int, int, unsigned int))(*(void***)sound_buffer)[12])(sound_buffer, 0, 0, dwFlags);
            if (dwFlags == 0) {
                ((int (C2_HOOK_STDCALL *)(void*, unsigned int))(*(void***)sound_buffer)[13])(sound_buffer, 0);
            }
        }
    }
    PDS3UpdateChannelVolume(pChannel);
    PDS3UpdateChannelFrequency(pChannel);
    (void)status;
    return 1;
}
