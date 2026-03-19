#ifndef MOD_PLAYER_H
#define MOD_PLAYER_H

#include <stdint.h>
#include <string.h>
#include <stdlib.h>

#define MOD_MAX_SAMPLES            99u
#define MOD_MAX_CHANNELS            8u
#define MOD_SAMPLE_POOL_SIZE   PLAYER_SHARED_MOD_SAMPLE_BYTES
#define MOD_S3M_PATTERN_CACHE_SIZE PLAYER_SHARED_MOD_PAT_BYTES
#define MOD_MAX_PATTERNS         256u
#define MOD_OUTPUT_RATE         22050ul
#define MOD_DAC_SPI_BRG             2u
#define MOD_CORE_TIMER_HZ    64000000ul
#define MOD_LOAD_SLICE_BYTES      4096ul
#define MOD_UI_REFRESH_IDLE_TICKS  (MOD_CORE_TIMER_HZ / 4ul)
#define MOD_UI_REFRESH_PLAY_TICKS  (MOD_CORE_TIMER_HZ)
#define MOD_USB_SERVICE_TICKS      (MOD_CORE_TIMER_HZ / 120ul)
#define MOD_TOUCH_PLAY_TICKS       (MOD_CORE_TIMER_HZ / 90ul)
#define MOD_TOUCH_IDLE_TICKS       (MOD_CORE_TIMER_HZ / 120ul)
#define MOD_TIMER3_PBCLK_HZ   64000000ul
#define MOD_TIMER3_PR         ((unsigned int)((MOD_TIMER3_PBCLK_HZ / MOD_OUTPUT_RATE) - 1ul))
#define MOD_AUDIO_RING_FRAMES 8192u
#define MOD_AUDIO_RING_MASK   (MOD_AUDIO_RING_FRAMES - 1u)
#define MOD_AUDIO_FILL_TARGET 6144u
#define MOD_AUDIO_FILL_BURST  1024u

#define MOD_DAC_WS_LAT       PORTEbits.RE3
#define MOD_DAC_WS_TRIS      TRISEbits.TRISE3

#define MOD_BTN_Y            196u
#define MOD_BTN_H             32u
#define MOD_BTN_W             56u
#define MOD_BTN_GAP            6u
#define MOD_BTN_BACK_X         8u
#define MOD_BTN_PREV_X       (MOD_BTN_BACK_X + MOD_BTN_W + MOD_BTN_GAP)
#define MOD_BTN_PLAY_X       (MOD_BTN_PREV_X + MOD_BTN_W + MOD_BTN_GAP)
#define MOD_BTN_STOP_X       (MOD_BTN_PLAY_X + MOD_BTN_W + MOD_BTN_GAP)
#define MOD_BTN_NEXT_X       (MOD_BTN_STOP_X + MOD_BTN_W + MOD_BTN_GAP)
#define MOD_RAND_X          250u
#define MOD_RAND_Y           30u
#define MOD_RAND_W           60u
#define MOD_RAND_H           24u

#define MOD_PLAY_STOPPED       0u
#define MOD_PLAY_PLAYING       1u
#define MOD_PLAY_PAUSED        2u
#define MOD_PLAY_ERROR         3u

#define MOD_SIG(a,b,c,d)   (((unsigned long)(a)<<24) | ((unsigned long)(b)<<16) | ((unsigned long)(c)<<8) | (unsigned long)(d))

#define MOD_FMT_MOD                1u
#define MOD_FMT_S3M                2u
#define MOD_FMT_XM                 3u


typedef struct
{
    char name[29];
    unsigned long length;
    unsigned char volume;
    unsigned long loop_start;
    unsigned long loop_length;
    unsigned long data_offset;
    unsigned long c2spd;
    signed char *data;
} MOD_SAMPLE;

typedef struct
{
    unsigned long file_offset;
    unsigned int packed_len;
} MOD_S3M_PATTERN;

typedef struct
{
    char title[29];
    unsigned char format;
    unsigned char channels;
    unsigned char song_length;
    unsigned char restart_pos;
    unsigned char orders[128];
    unsigned char pattern_count;
    unsigned long pattern_offset;
    unsigned long sample_data_offset;
    unsigned long total_sample_bytes;
    MOD_SAMPLE sample[MOD_MAX_SAMPLES];
    MOD_S3M_PATTERN s3m_pattern[MOD_MAX_PATTERNS];
} MOD_SONG;

typedef struct
{
    unsigned char active;
    unsigned char sample_index;
    unsigned char volume;
    unsigned char effect;
    unsigned char effect_param;
    unsigned char tone_porta_speed;
    unsigned char vibrato_speed;
    unsigned char vibrato_depth;
    unsigned char vibrato_pos;
    unsigned char port_up_memory;
    unsigned char port_down_memory;
    unsigned char volslide_memory;
    unsigned char sample_offset_memory;
    unsigned int current_period;
    unsigned int base_period;
    unsigned int porta_target_period;
    unsigned long step_fp;
    unsigned long pos_fp;
    unsigned char note_index;
    unsigned char base_note_index;
    unsigned long c2spd;
} MOD_VOICE;

static MOD_SONG g_mod_song;
static MOD_VOICE g_mod_voice[MOD_MAX_CHANNELS];
static signed char *g_mod_sample_pool = 0;
static unsigned char *g_mod_s3m_pat_cache = 0;
static unsigned short g_mod_s3m_pat_row_ofs[64];
static unsigned int g_mod_s3m_pat_cached_index = 0xFFFFu;
static unsigned int g_mod_s3m_pat_cached_len = 0u;
static unsigned long g_mod_sample_pool_used = 0ul;
static unsigned int g_mod_selected_entry = 0u;
static unsigned char g_mod_state = MOD_PLAY_STOPPED;
static unsigned char g_mod_tick = 0u;
static unsigned char g_mod_speed = 6u;
static unsigned int g_mod_bpm = 125u;
static unsigned char g_mod_init_speed = 6u;
static unsigned int g_mod_init_bpm = 125u;
static unsigned long g_mod_samples_per_tick = 0ul;
static unsigned long g_mod_tick_sample_accum = 0ul;
static unsigned char g_mod_order = 0u;
static unsigned char g_mod_row = 0u;
static unsigned char g_mod_pending_jump_order = 0xFFu;
static unsigned char g_mod_pending_break_row = 0xFFu;
static unsigned char g_mod_error_text[40];
static unsigned int g_mod_last_ui_state = 0xFFFFu;
static unsigned int g_mod_last_ui_order = 0xFFFFu;
static unsigned int g_mod_last_ui_row = 0xFFFFu;
static unsigned int g_mod_last_ui_pattern = 0xFFFFu;
static unsigned int g_mod_last_ui_bpm = 0xFFFFu;
static unsigned int g_mod_last_ui_speed = 0xFFFFu;
static unsigned long g_mod_last_ui_time_cs = 0xFFFFFFFFul;
static unsigned int g_mod_play_time_cs = 0u;
static unsigned int g_mod_btn_down = 0u;
static unsigned int g_mod_btn_down_now = 0u;
static unsigned int g_mod_touch_last = 0u;
static unsigned int g_mod_touch_last_x = 0u;
static unsigned int g_mod_touch_last_y = 0u;
static unsigned int g_mod_spi2_brg_save = 0u;
static unsigned char g_mod_audio_hw_active = 0u;
static volatile unsigned int g_mod_audio_rd = 0u;
static volatile unsigned int g_mod_audio_wr = 0u;
static volatile signed short g_mod_audio_ring_l[MOD_AUDIO_RING_FRAMES];
static volatile signed short g_mod_audio_ring_r[MOD_AUDIO_RING_FRAMES];
static volatile unsigned long g_mod_audio_underruns = 0ul;
static unsigned short g_mod_s3m_chan_map[32];
static unsigned char g_mod_song_finished = 0u;
static unsigned char g_mod_rand_mode = 0u;

static void MOD_TaskAudio(void);
static unsigned int MOD_IsUIDirty(void);
static unsigned int MOD_GetUIRefreshTicks(void);
static unsigned int MOD_GetTouchTicks(void);
static void MOD_ShowErrorAndWait(void);
static void MOD_StopSongCore(unsigned char mark_finished);
static unsigned char MOD_EnsureWorkMemory(void);
static void MOD_ReleaseWorkMemory(void);

static const unsigned int g_mod_period_table[36] =
{
    1712u,1616u,1524u,1440u,1356u,1280u,1208u,1140u,1076u,1016u,960u,906u,
     856u, 808u, 762u, 720u, 678u, 640u, 604u, 570u, 538u, 508u,480u,453u,
     428u, 404u, 381u, 360u, 339u, 320u, 302u, 285u, 269u, 254u,240u,226u
};

static const signed short g_mod_vibrato_sine[32] =
{
      0,  49,  97, 141, 180, 212, 235, 250,
    255, 250, 235, 212, 180, 141,  97,  49,
      0, -49, -97,-141,-180,-212,-235,-250,
   -255,-250,-235,-212,-180,-141, -97, -49
};

static const unsigned long g_mod_semitone_ratio_fp[12] =
{
    65536ul, 69433ul, 73561ul, 77936ul, 82570ul, 87483ul,
    92682ul, 98179ul, 103983ul, 110107ul, 116562ul, 123366ul
};


static unsigned int MOD_CoreTimerGet(void)
{
    unsigned int v;
    __asm__ volatile("mfc0 %0,$9" : "=r"(v));
    return v;
}

static unsigned char MOD_TimeReached(unsigned int now,unsigned int target)
{
    if(((int)(now - target)) >= 0) return 1u;
    return 0u;
}

static void MOD_SetError(const char *txt)
{
    unsigned int i = 0u;
    while((i < (unsigned int)(sizeof(g_mod_error_text) - 1u)) && (txt[i] != 0))
    {
        g_mod_error_text[i] = (unsigned char)txt[i];
        i++;
    }
    g_mod_error_text[i] = 0u;
}

static unsigned char MOD_ReadU8(unsigned long pos,unsigned char *v)
{
    return FS_Read_CurrentFile_Byte(pos,v);
}

static unsigned int MOD_ReadBE16(const unsigned char *p)
{
    return ((unsigned int)p[0] << 8) | (unsigned int)p[1];
}

static unsigned int MOD_ReadLE16Local(const unsigned char *p)
{
    return (unsigned int)p[0] | ((unsigned int)p[1] << 8);
}

static unsigned long MOD_ReadLE32Local(const unsigned char *p)
{
    return (unsigned long)p[0] | ((unsigned long)p[1] << 8) | ((unsigned long)p[2] << 16) | ((unsigned long)p[3] << 24);
}

static unsigned long MOD_ReadLE24Local(const unsigned char *p)
{
    return (unsigned long)p[0] | ((unsigned long)p[1] << 8) | ((unsigned long)p[2] << 16);
}

static unsigned long MOD_ReadS3MMemSeg(const unsigned char *p)
{
    unsigned long para;
    para = ((unsigned long)p[0] << 16) | ((unsigned long)p[2] << 8) | (unsigned long)p[1];
    return para * 16ul;
}

static void MOD_ReleaseWorkMemory(void)
{
    g_mod_sample_pool = 0;
    g_mod_s3m_pat_cache = 0;
    g_mod_sample_pool_used = 0ul;
    g_mod_s3m_pat_cached_index = 0xFFFFu;
    g_mod_s3m_pat_cached_len = 0u;
    PlayerSharedRelease(PLAYER_MEM_OWNER_MOD);
}

static unsigned char MOD_EnsureWorkMemory(void)
{
    if(PlayerSharedAcquire(PLAYER_MEM_OWNER_MOD) == 0u)
    {
        MOD_SetError("PLAYER BUSY");
        return 0u;
    }
    g_mod_sample_pool = g_player_shared_big.mod_sample_pool;
    g_mod_s3m_pat_cache = g_player_shared_small.mod_pat_cache;
    g_mod_sample_pool_used = 0ul;
    g_mod_s3m_pat_cached_index = 0xFFFFu;
    g_mod_s3m_pat_cached_len = 0u;
    return 1u;
}

static unsigned char MOD_IsXMHeader(const unsigned char *hdr)
{
    static const char sig[17] = "Extended Module: ";
    unsigned int i;
    for(i=0u;i<17u;i++)
    {
        if(hdr[i] != (unsigned char)sig[i]) return 0u;
    }
    return 1u;
}

static unsigned long MOD_TotalSampleBytes(void)
{
    unsigned int i;
    unsigned long total = 0ul;
    for(i=0u;i<MOD_MAX_SAMPLES;i++)
    {
        total += g_mod_song.sample[i].length;
    }
    return total;
}

static unsigned char MOD_ParseChannelCount(unsigned char sig0,unsigned char sig1,unsigned char sig2,unsigned char sig3,unsigned char *channels)
{
    unsigned int ch = 0u;
    unsigned long sig = MOD_SIG(sig0,sig1,sig2,sig3);

    if((sig == MOD_SIG('M','.','K','.')) ||
       (sig == MOD_SIG('M','!','K','!')) ||
       (sig == MOD_SIG('F','L','T','4')))
    {
        *channels = 4u;
        return 1u;
    }

    if((sig1 == 'C') && (sig2 == 'H') && (sig3 == 'N') && (sig0 >= '1') && (sig0 <= '9'))
    {
        ch = (unsigned int)(sig0 - '0');
    }
    else if((sig2 == 'C') && (sig3 == 'H') && (sig0 >= '0') && (sig0 <= '9') && (sig1 >= '0') && (sig1 <= '9'))
    {
        ch = (unsigned int)(sig0 - '0') * 10u + (unsigned int)(sig1 - '0');
    }
    else if((sig == MOD_SIG('O','K','T','A')) || (sig == MOD_SIG('C','D','8','1')))
    {
        ch = 8u;
    }

    if((ch >= 1u) && (ch <= MOD_MAX_CHANNELS))
    {
        *channels = (unsigned char)ch;
        return 1u;
    }

    return 0u;
}

static void MOD_DrawLoadProgress(const unsigned char *line1,unsigned long done,unsigned long total)
{
    char numbuf[16];
    unsigned long pct;
    unsigned int barw;

    UI_FillScreen(Black);
    UI_DrawCenteredMessage((const unsigned char *)"MODULE PLAYER",38u,Black,White);
    UI_DrawCenteredMessage(line1,84u,Black,White);

    if(total == 0ul) pct = 0ul;
    else pct = (done * 100ul) / total;
    if(pct > 100ul) pct = 100ul;

    UI_DrawFrame(30u,126u,260u,18u,White);
    barw = (unsigned int)((pct * 256ul) / 100ul);
    UI_FillRect(32u,128u,barw,14u,Blue);

    tostring3(pct,numbuf);
    UI_Text((const unsigned char *)numbuf,132u,160u,1u,Black,White);
    UI_Text((const unsigned char *)"%",160u,160u,1u,Black,White);
    UI_DrawFooter((const unsigned char *)"Loading module data from USB");
}

static unsigned char MOD_S3M_BuildRowOffsetsRaw(const unsigned char *data,unsigned int packed_len,unsigned short *row_ofs)
{
    unsigned int row = 0u;
    unsigned int pos = 0u;
    unsigned char token;

    if((data == 0) || (row_ofs == 0)) return 0u;
    row_ofs[0] = 0u;

    while((row < 64u) && (pos < packed_len))
    {
        token = data[pos++];
        if(token == 0u)
        {
            row++;
            if(row < 64u) row_ofs[row] = (unsigned short)pos;
            continue;
        }
        if((token & 0x20u) != 0u) pos += 2u;
        if((token & 0x40u) != 0u) pos += 1u;
        if((token & 0x80u) != 0u) pos += 2u;
    }
    while(row < 64u)
    {
        row++;
        if(row < 64u) row_ofs[row] = (unsigned short)packed_len;
    }
    return 1u;
}

static unsigned char MOD_S3M_LoadPatternToCache(unsigned char pattern)
{
    unsigned long i;
    unsigned char value;
    MOD_S3M_PATTERN *pat;

    if(pattern >= MOD_MAX_PATTERNS) return 0u;
    if(g_mod_s3m_pat_cached_index == (unsigned int)pattern) return 1u;
    pat = &g_mod_song.s3m_pattern[pattern];
    if(pat->packed_len > MOD_S3M_PATTERN_CACHE_SIZE)
    {
        MOD_SetError("PAT TOO BIG");
        return 0u;
    }
    if((pat->file_offset + (unsigned long)pat->packed_len) > FS_Get_CurrentFile_Size())
    {
        MOD_SetError("BAD PAT PTR");
        return 0u;
    }
    for(i=0ul;i<(unsigned long)pat->packed_len;i++)
    {
        if(MOD_ReadU8(pat->file_offset + i,&value) == 0u)
        {
            MOD_SetError("PAT READ FAIL");
            return 0u;
        }
        g_mod_s3m_pat_cache[i] = value;
        if((i & 255ul) == 0ul) USBH_Service();
    }
    if(MOD_S3M_BuildRowOffsetsRaw(g_mod_s3m_pat_cache,pat->packed_len,g_mod_s3m_pat_row_ofs) == 0u)
    {
        MOD_SetError("PAT DECODE FAIL");
        return 0u;
    }
    g_mod_s3m_pat_cached_len = pat->packed_len;
    g_mod_s3m_pat_cached_index = (unsigned int)pattern;
    return 1u;
}

static void MOD_S3M_ScanPatternUsedSamples(unsigned char pattern,unsigned char *used,unsigned int insnum)
{
    unsigned int pos;
    unsigned char token;
    unsigned char inst;
    MOD_S3M_PATTERN *pat;

    if((used == 0) || (pattern >= MOD_MAX_PATTERNS)) return;
    pat = &g_mod_song.s3m_pattern[pattern];
    if((pat->packed_len == 0u) || (MOD_S3M_LoadPatternToCache(pattern) == 0u)) return;
    pos = 0u;
    while(pos < g_mod_s3m_pat_cached_len)
    {
        token = g_mod_s3m_pat_cache[pos++];
        if(token == 0u) continue;
        inst = 0u;
        if((token & 0x20u) != 0u)
        {
            if((pos + 1u) > g_mod_s3m_pat_cached_len) break;
            pos++; /* note */
            inst = g_mod_s3m_pat_cache[pos++];
            if((inst >= 1u) && (inst <= insnum)) used[inst - 1u] = 1u;
        }
        if((token & 0x40u) != 0u)
        {
            if(pos >= g_mod_s3m_pat_cached_len) break;
            pos++;
        }
        if((token & 0x80u) != 0u)
        {
            if((pos + 1u) > g_mod_s3m_pat_cached_len) break;
            pos += 2u;
        }
    }
}

static unsigned char MOD_LoadMODFile(unsigned int entry)
{
    unsigned char hdr[1084];
    unsigned int i;
    unsigned long j;
    unsigned char channels = 0u;
    unsigned int max_order = 0u;
    unsigned long pattern_bytes;
    unsigned long data_pos;
    unsigned long copied;
    unsigned long total_bytes;
    unsigned int sample_len_words;
    unsigned int loop_start_words;
    unsigned int loop_len_words;
    unsigned long current_offset;
    unsigned char value;

    (void)entry;
    memset(&g_mod_song,0,sizeof(g_mod_song));
    memset(g_mod_voice,0,sizeof(g_mod_voice));
    g_mod_sample_pool_used = 0ul;
    g_mod_init_speed = 6u;
    g_mod_init_bpm = 125u;
    MOD_SetError("LOAD ERROR");

    if(FS_Get_CurrentFile_Size() < 1084ul)
    {
        MOD_SetError("FILE TOO SMALL");
        return 0u;
    }

    for(i=0u;i<1084u;i++)
    {
        if(MOD_ReadU8((unsigned long)i,&hdr[i]) == 0u)
        {
            MOD_SetError("HEADER READ FAIL");
            return 0u;
        }
    }

    if(MOD_ParseChannelCount(hdr[1080],hdr[1081],hdr[1082],hdr[1083],&channels) == 0u)
    {
        MOD_SetError("UNSUPPORTED MOD");
        return 0u;
    }

    for(i=0u;i<20u;i++)
    {
        g_mod_song.title[i] = (char)hdr[i];
        if((unsigned char)g_mod_song.title[i] < 0x20u) g_mod_song.title[i] = ' ';
    }
    g_mod_song.title[20] = 0;
    g_mod_song.format = MOD_FMT_MOD;
    g_mod_song.channels = channels;
    g_mod_song.song_length = hdr[950];
    g_mod_song.restart_pos = hdr[951];
    if(g_mod_song.song_length == 0u) g_mod_song.song_length = 1u;
    if(g_mod_song.song_length > 128u) g_mod_song.song_length = 128u;

    for(i=0u;i<128u;i++)
    {
        g_mod_song.orders[i] = hdr[952u + i];
        if((i < g_mod_song.song_length) && (g_mod_song.orders[i] > max_order))
        {
            max_order = g_mod_song.orders[i];
        }
    }

    g_mod_song.pattern_count = (unsigned char)(max_order + 1u);
    g_mod_song.pattern_offset = 1084ul;
    pattern_bytes = (unsigned long)g_mod_song.pattern_count * 64ul * (unsigned long)channels * 4ul;
    g_mod_song.sample_data_offset = g_mod_song.pattern_offset + pattern_bytes;

    current_offset = g_mod_song.sample_data_offset;
    for(i=0u;i<MOD_MAX_SAMPLES;i++)
    {
        g_mod_song.sample[i].length = 0ul;
        g_mod_song.sample[i].volume = 0u;
        g_mod_song.sample[i].loop_start = 0ul;
        g_mod_song.sample[i].loop_length = 0ul;
        g_mod_song.sample[i].data_offset = 0ul;
        g_mod_song.sample[i].data = 0;
        g_mod_song.sample[i].c2spd = 8363ul;
        g_mod_song.sample[i].name[0] = 0;
    }

    for(i=0u;i<31u;i++)
    {
        unsigned int base = 20u + i * 30u;
        for(j=0u;j<22u;j++)
        {
            g_mod_song.sample[i].name[j] = (char)hdr[base + j];
            if((unsigned char)g_mod_song.sample[i].name[j] < 0x20u) g_mod_song.sample[i].name[j] = ' ';
        }
        g_mod_song.sample[i].name[22] = 0;

        sample_len_words = MOD_ReadBE16(&hdr[base + 22u]);
        loop_start_words = MOD_ReadBE16(&hdr[base + 26u]);
        loop_len_words = MOD_ReadBE16(&hdr[base + 28u]);

        g_mod_song.sample[i].length = (unsigned long)sample_len_words * 2ul;
        g_mod_song.sample[i].volume = hdr[base + 25u];
        if(g_mod_song.sample[i].volume > 64u) g_mod_song.sample[i].volume = 64u;
        g_mod_song.sample[i].loop_start = (unsigned long)loop_start_words * 2ul;
        g_mod_song.sample[i].loop_length = (unsigned long)loop_len_words * 2ul;
        g_mod_song.sample[i].data_offset = current_offset;
        g_mod_song.sample[i].data = 0;
        g_mod_song.sample[i].c2spd = 8363ul;

        if(g_mod_song.sample[i].loop_start > g_mod_song.sample[i].length)
        {
            g_mod_song.sample[i].loop_start = 0ul;
            g_mod_song.sample[i].loop_length = 0ul;
        }
        if((g_mod_song.sample[i].loop_start + g_mod_song.sample[i].loop_length) > g_mod_song.sample[i].length)
        {
            if(g_mod_song.sample[i].loop_start < g_mod_song.sample[i].length)
            {
                g_mod_song.sample[i].loop_length = g_mod_song.sample[i].length - g_mod_song.sample[i].loop_start;
            }
            else
            {
                g_mod_song.sample[i].loop_start = 0ul;
                g_mod_song.sample[i].loop_length = 0ul;
            }
        }
        if(g_mod_song.sample[i].loop_length < 2ul)
        {
            g_mod_song.sample[i].loop_length = 0ul;
        }

        current_offset += g_mod_song.sample[i].length;
    }

    g_mod_song.total_sample_bytes = MOD_TotalSampleBytes();
    if(g_mod_song.total_sample_bytes == 0ul)
    {
        MOD_SetError("NO SAMPLE DATA");
        return 0u;
    }

    if(MOD_EnsureWorkMemory() == 0u)
    {
        return 0u;
    }

    if(g_mod_song.total_sample_bytes > MOD_SAMPLE_POOL_SIZE)
    {
        MOD_SetError("MOD TOO LARGE FOR RAM");
        return 0u;
    }

    if(current_offset > FS_Get_CurrentFile_Size())
    {
        MOD_SetError("BAD SAMPLE OFFSETS");
        return 0u;
    }

    copied = 0ul;
    total_bytes = g_mod_song.total_sample_bytes;
    MOD_DrawLoadProgress((const unsigned char *)"READING MOD",0ul,total_bytes);

    for(i=0u;i<31u;i++)
    {
        g_mod_song.sample[i].data = &g_mod_sample_pool[g_mod_sample_pool_used];
        data_pos = g_mod_song.sample[i].data_offset;

        for(j=0u;j<g_mod_song.sample[i].length;j++)
        {
            if(MOD_ReadU8(data_pos + (unsigned long)j,&value) == 0u)
            {
                MOD_SetError("SAMPLE READ FAIL");
                return 0u;
            }
            g_mod_sample_pool[g_mod_sample_pool_used++] = (signed char)value;
            copied++;
            if((copied & (MOD_LOAD_SLICE_BYTES - 1ul)) == 0ul)
            {
                USBH_Service();
                MOD_DrawLoadProgress((const unsigned char *)"READING MOD",copied,total_bytes);
            }
        }
    }

    MOD_DrawLoadProgress((const unsigned char *)"LOAD COMPLETE",total_bytes,total_bytes);
    return 1u;
}

static unsigned char MOD_LoadS3MFile(unsigned int entry)
{
    unsigned char hdr[96];
    unsigned int i;
    unsigned int ordnum;
    unsigned int insnum;
    unsigned int patnum;
    unsigned long ptr_pos;
    unsigned long file_size;
    unsigned char value;
    unsigned short pp;
    unsigned long ofs;
    unsigned long total_bytes = 0ul;
    unsigned long copied = 0ul;
    unsigned char channels = 0u;

    (void)entry;
    memset(&g_mod_song,0,sizeof(g_mod_song));
    memset(g_mod_voice,0,sizeof(g_mod_voice));
    g_mod_sample_pool_used = 0ul;
    g_mod_init_speed = 6u;
    g_mod_init_bpm = 125u;
    MOD_SetError("LOAD ERROR");

    file_size = FS_Get_CurrentFile_Size();
    if(file_size < 96ul)
    {
        MOD_SetError("FILE TOO SMALL");
        return 0u;
    }

    for(i=0u;i<96u;i++)
    {
        if(MOD_ReadU8((unsigned long)i,&hdr[i]) == 0u)
        {
            MOD_SetError("HEADER READ FAIL");
            return 0u;
        }
    }

    if((hdr[28] != 0x1Au) || (hdr[29] != 0x10u) || (hdr[44] != 'S') || (hdr[45] != 'C') || (hdr[46] != 'R') || (hdr[47] != 'M'))
    {
        MOD_SetError("UNSUPPORTED S3M");
        return 0u;
    }

    for(i=0u;i<28u;i++)
    {
        g_mod_song.title[i] = (char)hdr[i];
        if((unsigned char)g_mod_song.title[i] < 0x20u) g_mod_song.title[i] = ' ';
    }
    g_mod_song.title[28] = 0;
    g_mod_song.format = MOD_FMT_S3M;

    ordnum = MOD_ReadLE16Local(&hdr[32]);
    insnum = MOD_ReadLE16Local(&hdr[34]);
    patnum = MOD_ReadLE16Local(&hdr[36]);
    if(insnum > MOD_MAX_SAMPLES)
    {
        MOD_SetError("S3M TOO MANY INS");
        return 0u;
    }
    if(patnum > MOD_MAX_PATTERNS)
    {
        MOD_SetError("S3M TOO MANY PATS");
        return 0u;
    }

    if(MOD_EnsureWorkMemory() == 0u)
    {
        return 0u;
    }

    g_mod_init_speed = hdr[49];
    if(g_mod_init_speed == 0u) g_mod_init_speed = 6u;
    g_mod_init_bpm = hdr[50];
    if(g_mod_init_bpm == 0u) g_mod_init_bpm = 125u;

    for(i=0u;i<32u;i++) g_mod_s3m_chan_map[i] = 0xFFFFu;
    for(i=0u;i<32u;i++)
    {
        if((hdr[64u+i] < 16u) && (channels < MOD_MAX_CHANNELS))
        {
            g_mod_s3m_chan_map[i] = channels;
            channels++;
        }
    }
    if(channels == 0u)
    {
        MOD_SetError("NO ACTIVE CHANS");
        return 0u;
    }
    g_mod_song.channels = channels;
    g_mod_song.pattern_count = (unsigned char)patnum;

    ptr_pos = 96ul;
    g_mod_song.song_length = 0u;
    for(i=0u;i<ordnum;i++)
    {
        if(MOD_ReadU8(ptr_pos + (unsigned long)i,&value) == 0u)
        {
            MOD_SetError("ORDER READ FAIL");
            return 0u;
        }
        if(value == 255u) break;
        if(value == 254u) continue;
        if(value >= patnum) continue;
        g_mod_song.orders[g_mod_song.song_length++] = value;
    }
    if(g_mod_song.song_length == 0u) g_mod_song.song_length = 1u;

    ptr_pos += (unsigned long)ordnum;

    g_mod_s3m_pat_cached_index = 0xFFFFu;
    g_mod_s3m_pat_cached_len = 0u;
    for(i=0u;i<patnum;i++)
    {
        g_mod_song.s3m_pattern[i].file_offset = 0ul;
        g_mod_song.s3m_pattern[i].packed_len = 0u;
    }

    /* load parapointers */
    {
        unsigned short ins_para[MOD_MAX_SAMPLES];
        unsigned short pat_para[MOD_MAX_PATTERNS];
        unsigned char shdr[80];
        unsigned long data_ptr;
        unsigned char flags;
        unsigned char pack;
        unsigned long loop_end;
        unsigned char has_loop;

        for(i=0u;i<insnum;i++)
        {
            unsigned char lo,hi;
            if(MOD_ReadU8(ptr_pos + (unsigned long)(i*2u),&lo) == 0u) { MOD_SetError("INS PTR FAIL"); return 0u; }
            if(MOD_ReadU8(ptr_pos + (unsigned long)(i*2u) + 1ul,&hi) == 0u) { MOD_SetError("INS PTR FAIL"); return 0u; }
            ins_para[i] = (unsigned short)((unsigned int)lo | ((unsigned int)hi << 8));
        }
        ptr_pos += (unsigned long)insnum * 2ul;

        for(i=0u;i<patnum;i++)
        {
            unsigned char lo,hi;
            if(MOD_ReadU8(ptr_pos + (unsigned long)(i*2u),&lo) == 0u) { MOD_SetError("PAT PTR FAIL"); return 0u; }
            if(MOD_ReadU8(ptr_pos + (unsigned long)(i*2u) + 1ul,&hi) == 0u) { MOD_SetError("PAT PTR FAIL"); return 0u; }
            pat_para[i] = (unsigned short)((unsigned int)lo | ((unsigned int)hi << 8));
        }

        for(i=0u;i<patnum;i++)
        {
            pp = pat_para[i];
            if(pp == 0u) continue;
            ofs = (unsigned long)pp * 16ul;
            if((ofs + 2ul) > file_size) { MOD_SetError("BAD PAT PTR"); return 0u; }
            if(MOD_ReadU8(ofs,&value) == 0u) { MOD_SetError("PAT LEN FAIL"); return 0u; }
            g_mod_song.s3m_pattern[i].packed_len = value;
            if(MOD_ReadU8(ofs+1ul,&value) == 0u) { MOD_SetError("PAT LEN FAIL"); return 0u; }
            g_mod_song.s3m_pattern[i].packed_len |= ((unsigned int)value << 8);
            if(g_mod_song.s3m_pattern[i].packed_len > MOD_S3M_PATTERN_CACHE_SIZE)
            {
                MOD_SetError("PAT TOO BIG");
                return 0u;
            }
            if((ofs + 2ul + (unsigned long)g_mod_song.s3m_pattern[i].packed_len) > file_size)
            {
                MOD_SetError("BAD PAT PTR");
                return 0u;
            }
            g_mod_song.s3m_pattern[i].file_offset = ofs + 2ul;
        }

        for(i=0u;i<MOD_MAX_SAMPLES;i++)
        {
            g_mod_song.sample[i].length = 0ul;
            g_mod_song.sample[i].volume = 0u;
            g_mod_song.sample[i].loop_start = 0ul;
            g_mod_song.sample[i].loop_length = 0ul;
            g_mod_song.sample[i].data_offset = 0ul;
            g_mod_song.sample[i].data = 0;
            g_mod_song.sample[i].c2spd = 8363ul;
            g_mod_song.sample[i].name[0] = 0;
        }

        for(i=0u;i<insnum;i++)
        {
            ofs = (unsigned long)ins_para[i] * 16ul;
            if((ofs + 80ul) > file_size) { MOD_SetError("BAD INS PTR"); return 0u; }
            for(pp=0u; pp<80u; pp++)
            {
                if(MOD_ReadU8(ofs + (unsigned long)pp,&shdr[pp]) == 0u)
                {
                    MOD_SetError("INS READ FAIL");
                    return 0u;
                }
            }

            if((shdr[0] != 1u) || (shdr[76] != 'S') || (shdr[77] != 'C') || (shdr[78] != 'R') || (shdr[79] != 'S'))
            {
                continue;
            }

            pack = shdr[30];
            flags = shdr[31];
            if(pack != 0u) continue;
            if((flags & 0x02u) != 0u) continue; /* stereo not supported */
            if((flags & 0x04u) != 0u) continue; /* 16-bit not supported */

            for(pp=0u; pp<28u; pp++)
            {
                g_mod_song.sample[i].name[pp] = (char)shdr[48u + pp];
                if((unsigned char)g_mod_song.sample[i].name[pp] < 0x20u) g_mod_song.sample[i].name[pp] = ' ';
            }
            g_mod_song.sample[i].name[28] = 0;
            /*
             * Classic ST3 S3M files store MEMSEG as: high byte, then low word.
             * Length / loop / C2SPD are effectively low-word values in the
             * original format, and some files leave the upper word garbage.
             */
            g_mod_song.sample[i].length = (unsigned long)MOD_ReadLE16Local(&shdr[16]);
            g_mod_song.sample[i].loop_start = (unsigned long)MOD_ReadLE16Local(&shdr[20]);
            loop_end = (unsigned long)MOD_ReadLE16Local(&shdr[24]);
            g_mod_song.sample[i].volume = shdr[28];
            if(g_mod_song.sample[i].volume > 64u) g_mod_song.sample[i].volume = 64u;
            g_mod_song.sample[i].c2spd = (unsigned long)MOD_ReadLE16Local(&shdr[32]);
            if(g_mod_song.sample[i].c2spd == 0ul) g_mod_song.sample[i].c2spd = 8363ul;
            has_loop = (unsigned char)(flags & 0x01u);
            if((has_loop != 0u) && (loop_end > g_mod_song.sample[i].loop_start) && (loop_end <= g_mod_song.sample[i].length))
            {
                g_mod_song.sample[i].loop_length = loop_end - g_mod_song.sample[i].loop_start;
            }
            else
            {
                g_mod_song.sample[i].loop_start = 0ul;
                g_mod_song.sample[i].loop_length = 0ul;
            }
            data_ptr = MOD_ReadS3MMemSeg(&shdr[13]);
            g_mod_song.sample[i].data_offset = data_ptr;

            if((g_mod_song.sample[i].length != 0ul) && ((data_ptr + g_mod_song.sample[i].length) > file_size))
            {
                MOD_SetError("BAD SAMPLE PTR");
                return 0u;
            }
            total_bytes += g_mod_song.sample[i].length;
        }
    }

    {
        unsigned char used_sample[MOD_MAX_SAMPLES];
        unsigned char seen_pat[MOD_MAX_PATTERNS];
        unsigned int ord_i;
        unsigned char pat_idx;
        for(i=0u;i<MOD_MAX_SAMPLES;i++) used_sample[i] = 0u;
        for(i=0u;i<MOD_MAX_PATTERNS;i++) seen_pat[i] = 0u;
        for(ord_i=0u; ord_i<g_mod_song.song_length; ord_i++)
        {
            pat_idx = g_mod_song.orders[ord_i];
            if((pat_idx < patnum) && (seen_pat[pat_idx] == 0u))
            {
                seen_pat[pat_idx] = 1u;
                MOD_S3M_ScanPatternUsedSamples(pat_idx,used_sample,insnum);
            }
        }
        total_bytes = 0ul;
        for(i=0u;i<insnum;i++)
        {
            if((g_mod_song.sample[i].length != 0ul) && (used_sample[i] != 0u))
            {
                total_bytes += g_mod_song.sample[i].length;
            }
            else
            {
                g_mod_song.sample[i].length = 0ul;
                g_mod_song.sample[i].loop_start = 0ul;
                g_mod_song.sample[i].loop_length = 0ul;
            }
        }
        g_mod_s3m_pat_cached_index = 0xFFFFu;
        g_mod_s3m_pat_cached_len = 0u;
    }

    g_mod_song.total_sample_bytes = total_bytes;
    if(total_bytes == 0ul)
    {
        MOD_SetError("NO SAMPLE DATA");
        return 0u;
    }
    if(total_bytes > MOD_SAMPLE_POOL_SIZE)
    {
        MOD_SetError("S3M TOO LARGE RAM");
        return 0u;
    }

    MOD_DrawLoadProgress((const unsigned char *)"READING S3M",0ul,total_bytes);
    for(i=0u;i<insnum;i++)
    {
        if(g_mod_song.sample[i].length == 0ul) continue;
        g_mod_song.sample[i].data = &g_mod_sample_pool[g_mod_sample_pool_used];
        for(ofs=0ul; ofs<g_mod_song.sample[i].length; ofs++)
        {
            if(MOD_ReadU8(g_mod_song.sample[i].data_offset + ofs,&value) == 0u)
            {
                MOD_SetError("SAMPLE READ FAIL");
                return 0u;
            }
            g_mod_sample_pool[g_mod_sample_pool_used++] = (signed char)((int)value - 128);
            copied++;
            if((copied & (MOD_LOAD_SLICE_BYTES - 1ul)) == 0ul)
            {
                USBH_Service();
                MOD_DrawLoadProgress((const unsigned char *)"READING S3M",copied,total_bytes);
            }
        }
    }

    MOD_DrawLoadProgress((const unsigned char *)"LOAD COMPLETE",total_bytes,total_bytes);
    return 1u;
}

static unsigned char MOD_LoadCurrentFile(unsigned int entry)
{
    unsigned char hdr[64];
    unsigned int i;

    if(FS_Open_File_By_Index(entry) == 0u)
    {
        MOD_SetError("OPEN FAIL");
        return 0u;
    }

    for(i=0u;i<64u;i++)
    {
        if(MOD_ReadU8((unsigned long)i,&hdr[i]) == 0u)
        {
            MOD_SetError("HEADER READ FAIL");
            return 0u;
        }
    }

    if(MOD_IsXMHeader(hdr) != 0u)
    {
        MOD_SetError("XM NEXT BUILD");
        return 0u;
    }

    if((hdr[28] == 0x1Au) && (hdr[29] == 0x10u) && (hdr[44] == 'S') && (hdr[45] == 'C') && (hdr[46] == 'R') && (hdr[47] == 'M'))
    {
        return MOD_LoadS3MFile(entry);
    }

    return MOD_LoadMODFile(entry);
}

static unsigned int MOD_CalcStep(unsigned int period)
{
    unsigned long long num;
    unsigned long long den;
    if(period == 0u) return 0u;
    num = (7093789ull << 16);
    den = (unsigned long long)period * 2ull * (unsigned long long)MOD_OUTPUT_RATE;
    if(den == 0ull) return 0u;
    return (unsigned int)(num / den);
}

static unsigned long MOD_CalcSamplesPerTick(void)
{
    unsigned long v;
    if(g_mod_bpm == 0u) g_mod_bpm = 125u;
    v = (unsigned long)((MOD_OUTPUT_RATE * 5ul) / (2ul * (unsigned long)g_mod_bpm));
    if(v == 0ul) v = 1ul;
    return v;
}

static unsigned long MOD_CalcStepS3M(unsigned long c2spd,unsigned char note_index)
{
    long delta;
    unsigned int octs;
    unsigned int semi;
    unsigned long long freq;

    if(c2spd == 0ul) c2spd = 8363ul;
    delta = (long)note_index - 48l;
    freq = (unsigned long long)c2spd;

    if(delta >= 0)
    {
        octs = (unsigned int)(delta / 12l);
        semi = (unsigned int)(delta % 12l);
        freq = (freq * (unsigned long long)g_mod_semitone_ratio_fp[semi]) >> 16;
        freq <<= octs;
    }
    else
    {
        delta = -delta;
        octs = (unsigned int)(delta / 12l);
        semi = (unsigned int)(delta % 12l);
        freq = (freq << 16) / (unsigned long long)g_mod_semitone_ratio_fp[semi];
        freq >>= octs;
    }

    if(freq == 0ull) freq = 1ull;
    return (unsigned long)((freq << 16) / (unsigned long long)MOD_OUTPUT_RATE);
}

static void MOD_UpdateVoiceStep(MOD_VOICE *v)
{
    if(g_mod_song.format == MOD_FMT_S3M)
    {
        v->step_fp = MOD_CalcStepS3M(v->c2spd, v->note_index);
    }
    else
    {
        v->step_fp = MOD_CalcStep(v->current_period);
    }
}

static unsigned int MOD_NearestPeriodIndex(unsigned int period)
{
    unsigned int i;
    unsigned int best = 0u;
    unsigned int bestd = 0xFFFFu;
    unsigned int d;
    for(i=0u;i<36u;i++)
    {
        if(g_mod_period_table[i] > period) d = g_mod_period_table[i] - period;
        else d = period - g_mod_period_table[i];
        if(d < bestd)
        {
            bestd = d;
            best = i;
        }
    }
    return best;
}

static unsigned int MOD_ApplyArpToPeriod(unsigned int base_period,unsigned char semitone)
{
    unsigned int idx;
    idx = MOD_NearestPeriodIndex(base_period);
    idx += (unsigned int)semitone;
    if(idx >= 36u) idx = 35u;
    return g_mod_period_table[idx];
}

static void MOD_ResetVoice(MOD_VOICE *v)
{
    memset(v,0,sizeof(MOD_VOICE));
}

static void MOD_ClearVoices(void)
{
    unsigned int i;
    for(i=0u;i<MOD_MAX_CHANNELS;i++)
    {
        MOD_ResetVoice(&g_mod_voice[i]);
    }
}

static void MOD_StartVoiceNote(MOD_VOICE *v,unsigned int period,unsigned char sample_index,unsigned char restart_sample)
{
    MOD_SAMPLE *s;
    if(sample_index >= MOD_MAX_SAMPLES) return;
    s = &g_mod_song.sample[sample_index];
    if(s->length == 0ul)
    {
        v->active = 0u;
        return;
    }
    v->sample_index = sample_index;
    v->current_period = period;
    v->base_period = period;
    v->c2spd = s->c2spd;
    MOD_UpdateVoiceStep(v);
    v->active = 1u;
    if(restart_sample != 0u)
    {
        v->pos_fp = 0ul;
    }
}

static void MOD_StartVoiceNoteS3M(MOD_VOICE *v,unsigned char note_index,unsigned char sample_index,unsigned char restart_sample)
{
    MOD_SAMPLE *s;
    if(sample_index >= MOD_MAX_SAMPLES) return;
    s = &g_mod_song.sample[sample_index];
    if(s->length == 0ul)
    {
        v->active = 0u;
        return;
    }
    v->sample_index = sample_index;
    v->note_index = note_index;
    v->base_note_index = note_index;
    v->c2spd = s->c2spd;
    MOD_UpdateVoiceStep(v);
    v->active = 1u;
    if(restart_sample != 0u)
    {
        v->pos_fp = 0ul;
    }
}

static void MOD_ParseEvent(unsigned long row_offset,unsigned char *sample_num,unsigned int *period,unsigned char *effect,unsigned char *param)
{
    unsigned char b0,b1,b2,b3;
    MOD_ReadU8(row_offset + 0ul,&b0);
    MOD_ReadU8(row_offset + 1ul,&b1);
    MOD_ReadU8(row_offset + 2ul,&b2);
    MOD_ReadU8(row_offset + 3ul,&b3);
    *sample_num = (unsigned char)((b0 & 0xF0u) | ((b2 >> 4) & 0x0Fu));
    *period = (unsigned int)(((unsigned int)(b0 & 0x0Fu) << 8) | (unsigned int)b1);
    *effect = (unsigned char)(b2 & 0x0Fu);
    *param = b3;
}

static void MOD_ClampSongPos(void)
{
    if(g_mod_song.song_length == 0u) g_mod_song.song_length = 1u;
    if(g_mod_order >= g_mod_song.song_length) g_mod_order = 0u;
    if(g_mod_row >= 64u) g_mod_row = 0u;
}

static void MOD_AdvanceSongRow(void)
{
    if((g_mod_pending_jump_order != 0xFFu) && (g_mod_pending_break_row != 0xFFu))
    {
        g_mod_order = g_mod_pending_jump_order;
        g_mod_row = g_mod_pending_break_row;
    }
    else if(g_mod_pending_jump_order != 0xFFu)
    {
        g_mod_order = g_mod_pending_jump_order;
        g_mod_row = 0u;
    }
    else if(g_mod_pending_break_row != 0xFFu)
    {
        g_mod_order++;
        g_mod_row = g_mod_pending_break_row;
    }
    else
    {
        g_mod_row++;
        if(g_mod_row >= 64u)
        {
            g_mod_row = 0u;
            g_mod_order++;
        }
    }

    g_mod_pending_jump_order = 0xFFu;
    g_mod_pending_break_row = 0xFFu;

    if(g_mod_order >= g_mod_song.song_length)
    {
        if(g_mod_song.song_length != 0u) g_mod_order = (unsigned char)(g_mod_song.song_length - 1u);
        else g_mod_order = 0u;
        g_mod_row = 63u;
        MOD_StopSongCore(1u);
    }
}

static void MOD_RowEffectTick0(MOD_VOICE *v,unsigned char effect,unsigned char param,unsigned int period,unsigned char sample_num)
{
    unsigned int value;

    if(effect == 0x9u)
    {
        if(param != 0u) v->sample_offset_memory = param;
        if(v->active != 0u)
        {
            v->pos_fp = ((unsigned long)v->sample_offset_memory * 256ul) << 16;
        }
    }
    else if(effect == 0xCu)
    {
        v->volume = param;
        if(v->volume > 64u) v->volume = 64u;
    }
    else if(effect == 0xFu)
    {
        if(param == 0u)
        {
        }
        else if(param <= 32u)
        {
            g_mod_speed = param;
        }
        else
        {
            g_mod_bpm = param;
        }
        g_mod_samples_per_tick = MOD_CalcSamplesPerTick();
    }
    else if(effect == 0xBu)
    {
        g_mod_pending_jump_order = param;
    }
    else if(effect == 0xDu)
    {
        value = (unsigned int)((param >> 4) * 10u) + (unsigned int)(param & 0x0Fu);
        if(value > 63u) value = 63u;
        g_mod_pending_break_row = (unsigned char)value;
    }
    else if(effect == 0xEu)
    {
        if((param >> 4) == 0x1u)
        {
            if(v->current_period > (unsigned int)(param & 0x0Fu)) v->current_period -= (unsigned int)(param & 0x0Fu);
            else v->current_period = 113u;
            MOD_UpdateVoiceStep(v);
        }
        else if((param >> 4) == 0x2u)
        {
            v->current_period += (unsigned int)(param & 0x0Fu);
            if(v->current_period > 856u) v->current_period = 856u;
            MOD_UpdateVoiceStep(v);
        }
        else if((param >> 4) == 0xAu)
        {
            v->volume = (unsigned char)(v->volume + (param & 0x0Fu));
            if(v->volume > 64u) v->volume = 64u;
        }
        else if((param >> 4) == 0xBu)
        {
            if(v->volume > (param & 0x0Fu)) v->volume = (unsigned char)(v->volume - (param & 0x0Fu));
            else v->volume = 0u;
        }
    }

    (void)period;
    (void)sample_num;
}

static void MOD_RowEffectTick0_S3M(MOD_VOICE *v,unsigned char effect,unsigned char param)
{
    unsigned int value;
    if(effect == 1u)
    {
        if(param != 0u) g_mod_speed = param;
        g_mod_samples_per_tick = MOD_CalcSamplesPerTick();
    }
    else if(effect == 2u)
    {
        g_mod_pending_jump_order = param;
    }
    else if(effect == 3u)
    {
        value = (unsigned int)((param >> 4) * 10u) + (unsigned int)(param & 0x0Fu);
        if(value > 63u) value = 63u;
        g_mod_pending_break_row = (unsigned char)value;
    }
    else if(effect == 4u)
    {
        if(param != 0u) v->volslide_memory = param;
    }
    else if(effect == 8u)
    {
        if((param >> 4) != 0u) v->vibrato_speed = (unsigned char)(param >> 4);
        if((param & 0x0Fu) != 0u) v->vibrato_depth = (unsigned char)(param & 0x0Fu);
    }
    else if(effect == 20u)
    {
        if(param >= 32u) g_mod_bpm = param;
        g_mod_samples_per_tick = MOD_CalcSamplesPerTick();
    }
}

static void MOD_ProcessRow_MOD(void)
{
    unsigned long row_base;
    unsigned char pattern;
    unsigned int ch;
    unsigned char sample_num;
    unsigned int period;
    unsigned char effect;
    unsigned char param;
    MOD_VOICE *v;

    MOD_ClampSongPos();
    pattern = g_mod_song.orders[g_mod_order];
    row_base = g_mod_song.pattern_offset + (((unsigned long)pattern * 64ul) + (unsigned long)g_mod_row) * (unsigned long)g_mod_song.channels * 4ul;

    for(ch=0u; ch<g_mod_song.channels; ch++)
    {
        v = &g_mod_voice[ch];
        MOD_ParseEvent(row_base + (unsigned long)ch * 4ul,&sample_num,&period,&effect,&param);

        v->effect = effect;
        v->effect_param = param;

        if(effect == 0x1u)
        {
            if(param != 0u) v->port_up_memory = param;
        }
        else if(effect == 0x2u)
        {
            if(param != 0u) v->port_down_memory = param;
        }
        else if(effect == 0x3u)
        {
            if(param != 0u) v->tone_porta_speed = param;
        }
        else if(effect == 0x4u)
        {
            if((param >> 4) != 0u) v->vibrato_speed = (unsigned char)(param >> 4);
            if((param & 0x0Fu) != 0u) v->vibrato_depth = (unsigned char)(param & 0x0Fu);
        }
        else if(effect == 0xAu)
        {
            if(param != 0u) v->volslide_memory = param;
        }
        else if(effect == 0x5u)
        {
            if(param != 0u) v->volslide_memory = param;
        }
        else if(effect == 0x6u)
        {
            if(param != 0u) v->volslide_memory = param;
            if((param >> 4) != 0u) v->vibrato_speed = (unsigned char)(param >> 4);
            if((param & 0x0Fu) != 0u) v->vibrato_depth = (unsigned char)(param & 0x0Fu);
        }

        if(sample_num != 0u)
        {
            if((sample_num >= 1u) && (sample_num <= MOD_MAX_SAMPLES))
            {
                v->sample_index = (unsigned char)(sample_num - 1u);
                v->volume = g_mod_song.sample[v->sample_index].volume;
            }
        }

        if((effect == 0x3u) || (effect == 0x5u))
        {
            if(period != 0u)
            {
                v->porta_target_period = period;
                if(v->current_period == 0u)
                {
                    v->current_period = period;
                    v->base_period = period;
                    MOD_UpdateVoiceStep(v);
                }
            }
        }
        else if(period != 0u)
        {
            MOD_StartVoiceNote(v,period,v->sample_index,1u);
            if(effect == 0x9u)
            {
                if(param != 0u) v->sample_offset_memory = param;
                v->pos_fp = ((unsigned long)v->sample_offset_memory * 256ul) << 16;
            }
        }

        if(period != 0u)
        {
            v->base_period = v->current_period;
        }

        MOD_RowEffectTick0(v,effect,param,period,sample_num);
    }
}

static void MOD_ProcessRow_S3M(void)
{
    unsigned char pattern;
    MOD_S3M_PATTERN *pat;
    unsigned int pos;
    unsigned char token;
    unsigned int src_ch;
    unsigned int ch;
    unsigned char note = 255u;
    unsigned char inst = 0u;
    unsigned char vol = 255u;
    unsigned char fx = 0u;
    unsigned char param = 0u;
    MOD_VOICE *v;
    unsigned char note_index;

    MOD_ClampSongPos();
    pattern = g_mod_song.orders[g_mod_order];
    if(pattern >= MOD_MAX_PATTERNS) return;
    pat = &g_mod_song.s3m_pattern[pattern];
    if((pat->packed_len == 0u) || (g_mod_row >= 64u)) return;
    if(MOD_S3M_LoadPatternToCache(pattern) == 0u)
    {
        g_mod_state = MOD_PLAY_ERROR;
        return;
    }
    pos = g_mod_s3m_pat_row_ofs[g_mod_row];

    while(pos < g_mod_s3m_pat_cached_len)
    {
        token = g_mod_s3m_pat_cache[pos++];
        if(token == 0u) break;
        src_ch = (unsigned int)(token & 31u);
        note = 255u;
        inst = 0u;
        vol = 255u;
        fx = 0u;
        param = 0u;
        if((token & 0x20u) != 0u)
        {
            if((pos + 1u) >= g_mod_s3m_pat_cached_len) break;
            note = g_mod_s3m_pat_cache[pos++];
            inst = g_mod_s3m_pat_cache[pos++];
        }
        if((token & 0x40u) != 0u)
        {
            if(pos >= g_mod_s3m_pat_cached_len) break;
            vol = g_mod_s3m_pat_cache[pos++];
        }
        if((token & 0x80u) != 0u)
        {
            if((pos + 1u) >= g_mod_s3m_pat_cached_len) break;
            fx = g_mod_s3m_pat_cache[pos++];
            param = g_mod_s3m_pat_cache[pos++];
        }
        if(src_ch >= 32u) continue;
        ch = g_mod_s3m_chan_map[src_ch];
        if(ch == 0xFFFFu) continue;
        v = &g_mod_voice[ch];
        v->effect = fx;
        v->effect_param = param;

        if((inst >= 1u) && (inst <= MOD_MAX_SAMPLES))
        {
            v->sample_index = (unsigned char)(inst - 1u);
            v->volume = g_mod_song.sample[v->sample_index].volume;
            v->c2spd = g_mod_song.sample[v->sample_index].c2spd;
        }
        if((vol <= 64u))
        {
            v->volume = vol;
        }
        if(note == 254u)
        {
            v->active = 0u;
        }
        else if(note < 254u)
        {
            note_index = (unsigned char)((((unsigned int)note >> 4) * 12u) + ((unsigned int)note & 0x0Fu));
            if(((note & 0x0Fu) < 12u) && (v->sample_index < MOD_MAX_SAMPLES))
            {
                MOD_StartVoiceNoteS3M(v,note_index,v->sample_index,1u);
            }
        }
        MOD_RowEffectTick0_S3M(v,fx,param);
    }
}

static void MOD_ProcessRow(void)
{
    if(g_mod_song.format == MOD_FMT_S3M) MOD_ProcessRow_S3M();
    else MOD_ProcessRow_MOD();
}

static void MOD_DoVolumeSlide(MOD_VOICE *v,unsigned char param)
{
    unsigned char up = (unsigned char)(param >> 4);
    unsigned char dn = (unsigned char)(param & 0x0Fu);
    if(up != 0u)
    {
        v->volume = (unsigned char)(v->volume + up);
        if(v->volume > 64u) v->volume = 64u;
    }
    else
    {
        if(v->volume > dn) v->volume = (unsigned char)(v->volume - dn);
        else v->volume = 0u;
    }
}

static void MOD_ProcessTickEffects_MOD(void)
{
    unsigned int ch;
    MOD_VOICE *v;
    unsigned int delta;
    unsigned char sub;
    unsigned char x;

    for(ch=0u; ch<g_mod_song.channels; ch++)
    {
        v = &g_mod_voice[ch];
        switch(v->effect)
        {
            case 0x0u:
                x = 0u;
                if(v->effect_param != 0u)
                {
                    if((g_mod_tick % 3u) == 1u) x = (unsigned char)(v->effect_param >> 4);
                    else if((g_mod_tick % 3u) == 2u) x = (unsigned char)(v->effect_param & 0x0Fu);
                    v->current_period = MOD_ApplyArpToPeriod(v->base_period,x);
                    MOD_UpdateVoiceStep(v);
                }
                break;

            case 0x1u:
                delta = v->port_up_memory;
                if(delta == 0u) delta = v->effect_param;
                if(v->current_period > delta) v->current_period = (unsigned int)(v->current_period - delta);
                else v->current_period = 113u;
                v->base_period = v->current_period;
                MOD_UpdateVoiceStep(v);
                break;

            case 0x2u:
                delta = v->port_down_memory;
                if(delta == 0u) delta = v->effect_param;
                v->current_period = (unsigned int)(v->current_period + delta);
                if(v->current_period > 856u) v->current_period = 856u;
                v->base_period = v->current_period;
                MOD_UpdateVoiceStep(v);
                break;

            case 0x3u:
            case 0x5u:
                delta = v->tone_porta_speed;
                if(delta == 0u) delta = v->effect_param;
                if(v->porta_target_period != 0u)
                {
                    if(v->current_period < v->porta_target_period)
                    {
                        v->current_period = (unsigned int)(v->current_period + delta);
                        if(v->current_period > v->porta_target_period) v->current_period = v->porta_target_period;
                    }
                    else if(v->current_period > v->porta_target_period)
                    {
                        if(v->current_period > delta) v->current_period = (unsigned int)(v->current_period - delta);
                        else v->current_period = v->porta_target_period;
                        if(v->current_period < v->porta_target_period) v->current_period = v->porta_target_period;
                    }
                    v->base_period = v->current_period;
                    MOD_UpdateVoiceStep(v);
                }
                if(v->effect == 0x5u)
                {
                    MOD_DoVolumeSlide(v,(v->volslide_memory != 0u) ? v->volslide_memory : v->effect_param);
                }
                break;

            case 0x4u:
            case 0x6u:
                v->vibrato_pos = (unsigned char)(v->vibrato_pos + v->vibrato_speed);
                delta = (unsigned int)(((int)g_mod_vibrato_sine[v->vibrato_pos & 31u] * (int)v->vibrato_depth) / 32);
                if(g_mod_vibrato_sine[v->vibrato_pos & 31u] < 0)
                {
                    if(v->base_period > delta) v->current_period = (unsigned int)(v->base_period - delta);
                    else v->current_period = v->base_period;
                }
                else
                {
                    v->current_period = (unsigned int)(v->base_period + delta);
                }
                MOD_UpdateVoiceStep(v);
                if(v->effect == 0x6u)
                {
                    MOD_DoVolumeSlide(v,(v->volslide_memory != 0u) ? v->volslide_memory : v->effect_param);
                }
                break;

            case 0xAu:
                MOD_DoVolumeSlide(v,(v->volslide_memory != 0u) ? v->volslide_memory : v->effect_param);
                break;

            case 0xEu:
                sub = (unsigned char)(v->effect_param >> 4);
                if((sub == 0xCu) && (g_mod_tick == (unsigned char)(v->effect_param & 0x0Fu)))
                {
                    v->volume = 0u;
                }
                break;

            default:
                break;
        }
    }
}

static void MOD_ProcessTickEffects_S3M(void)
{
    unsigned int ch;
    MOD_VOICE *v;
    unsigned char x;

    for(ch=0u; ch<g_mod_song.channels; ch++)
    {
        v = &g_mod_voice[ch];
        if((v->effect != 10u) && (v->note_index != v->base_note_index))
        {
            v->note_index = v->base_note_index;
            MOD_UpdateVoiceStep(v);
        }
        switch(v->effect)
        {
            case 4u:
                MOD_DoVolumeSlide(v,(v->volslide_memory != 0u) ? v->volslide_memory : v->effect_param);
                break;
            case 10u:
                x = 0u;
                if(v->effect_param != 0u)
                {
                    if((g_mod_tick % 3u) == 1u) x = (unsigned char)(v->effect_param >> 4);
                    else if((g_mod_tick % 3u) == 2u) x = (unsigned char)(v->effect_param & 0x0Fu);
                    v->note_index = (unsigned char)(v->base_note_index + x);
                    MOD_UpdateVoiceStep(v);
                }
                break;
            default:
                break;
        }
    }
}

static void MOD_ProcessTickEffects(void)
{
    if(g_mod_song.format == MOD_FMT_S3M) MOD_ProcessTickEffects_S3M();
    else MOD_ProcessTickEffects_MOD();
}

static void MOD_AdvanceTick(void)
{
    if(g_mod_state != MOD_PLAY_PLAYING) return;

    if((unsigned char)(g_mod_tick + 1u) >= g_mod_speed)
    {
        g_mod_tick = 0u;
        MOD_AdvanceSongRow();
        MOD_ProcessRow();
    }
    else
    {
        g_mod_tick++;
        MOD_ProcessTickEffects();
    }
}

static signed short MOD_GetVoiceSample(MOD_VOICE *v)
{
    MOD_SAMPLE *s;
    unsigned long idx;
    unsigned long frac;
    signed long a;
    signed long b;
    signed long out;

    if((v->active == 0u) || (v->sample_index >= MOD_MAX_SAMPLES)) return 0;
    s = &g_mod_song.sample[v->sample_index];
    if((s->data == 0) || (s->length == 0ul)) return 0;

    idx = (v->pos_fp >> 16);
    if(idx >= s->length)
    {
        if(s->loop_length >= 2ul)
        {
            if(idx < s->loop_start) idx = s->loop_start;
            idx = s->loop_start + ((idx - s->loop_start) % s->loop_length);
            v->pos_fp = (idx << 16) | (v->pos_fp & 0xFFFFul);
        }
        else
        {
            v->active = 0u;
            return 0;
        }
    }

    frac = v->pos_fp & 0xFFFFul;
    a = (signed long)s->data[idx];
    if((idx + 1ul) < s->length)
    {
        b = (signed long)s->data[idx + 1ul];
    }
    else if(s->loop_length >= 2ul)
    {
        b = (signed long)s->data[s->loop_start];
    }
    else
    {
        b = a;
    }

    out = ((a * (signed long)(65536ul - frac)) + (b * (signed long)frac)) >> 16;

    v->pos_fp += v->step_fp;

    idx = (v->pos_fp >> 16);
    if(idx >= s->length)
    {
        if(s->loop_length >= 2ul)
        {
            if(idx < s->loop_start) idx = s->loop_start;
            idx = s->loop_start + ((idx - s->loop_start) % s->loop_length);
            v->pos_fp = (idx << 16) | (v->pos_fp & 0xFFFFul);
        }
        else
        {
            v->active = 0u;
        }
    }

    out = (out * (signed long)v->volume);
    return (signed short)out;
}

static unsigned int MOD_AudioRingLevel(void)
{
    return (unsigned int)((g_mod_audio_wr - g_mod_audio_rd) & MOD_AUDIO_RING_MASK);
}

static void MOD_AudioRingReset(void)
{
    g_mod_audio_rd = 0u;
    g_mod_audio_wr = 0u;
    g_mod_audio_underruns = 0ul;
}

static unsigned char MOD_AudioRingPush(signed short left,signed short right)
{
    unsigned int wr = g_mod_audio_wr;
    unsigned int next = (unsigned int)((wr + 1u) & MOD_AUDIO_RING_MASK);
    if(next == g_mod_audio_rd)
    {
        return 0u;
    }
    g_mod_audio_ring_l[wr] = left;
    g_mod_audio_ring_r[wr] = right;
    g_mod_audio_wr = next;
    return 1u;
}

static unsigned char MOD_AudioRingPop(signed short *left,signed short *right)
{
    unsigned int rd = g_mod_audio_rd;
    if(rd == g_mod_audio_wr)
    {
        return 0u;
    }
    *left = g_mod_audio_ring_l[rd];
    *right = g_mod_audio_ring_r[rd];
    g_mod_audio_rd = (unsigned int)((rd + 1u) & MOD_AUDIO_RING_MASK);
    return 1u;
}

static void MOD_DAC_ShortDelay(void)
{
    asm volatile("nop");
}

static void MOD_DAC_WriteByte(unsigned char b)
{
    volatile unsigned char dump;
    while(SPI2STATbits.SPITBF != 0u) { }
    SPI2BUF = b;
    while(SPI2STATbits.SPIRBF == 0u) { }
    dump = SPI2BUF;
    (void)dump;
}

static void MOD_OutputStereo(signed short left,signed short right)
{
    unsigned int l = (unsigned int)(uint16_t)left;
    unsigned int r = (unsigned int)(uint16_t)right;

    /* Match the user's proven TDA routine exactly:
       WS low  -> first 16-bit word (left)
       WS high -> second 16-bit word (right)
       low byte first, then high byte, signed 16-bit raw value. */
    MOD_DAC_WS_LAT = 0;
    
    MOD_DAC_WriteByte((unsigned char)(l & 0xFFu));
    
    MOD_DAC_WriteByte((unsigned char)((l >> 8) & 0xFFu));
   

    MOD_DAC_WS_LAT = 1;
     
    MOD_DAC_WriteByte((unsigned char)(r & 0xFFu));
    
    MOD_DAC_WriteByte((unsigned char)((r >> 8) & 0xFFu));
    

    MOD_DAC_WS_LAT = 0;
    
}

static void MOD_MixFrame(signed short *out_left,signed short *out_right)
{
    signed long mix_l = 0;
    signed long mix_r = 0;
    signed short vs;
    unsigned int ch;

    if(g_mod_state == MOD_PLAY_PLAYING)
    {
        for(ch=0u; ch<g_mod_song.channels; ch++)
        {
            vs = MOD_GetVoiceSample(&g_mod_voice[ch]);
            if((ch == 0u) || (ch == 3u) || ((ch & 1u) == 0u && g_mod_song.channels > 4u))
            {
                mix_l += (signed long)vs;
            }
            else
            {
                mix_r += (signed long)vs;
            }
        }

        if(g_mod_song.channels <= 4u)
        {
            mix_l = (mix_l * 5l) / 4l;
            mix_r = (mix_r * 5l) / 4l;
        }
    }

    if(mix_l > 32767l) mix_l = 32767l;
    if(mix_l < -32768l) mix_l = -32768l;
    if(mix_r > 32767l) mix_r = 32767l;
    if(mix_r < -32768l) mix_r = -32768l;

    *out_left = (signed short)mix_l;
    *out_right = (signed short)mix_r;

    if(g_mod_state == MOD_PLAY_PLAYING)
    {
        g_mod_tick_sample_accum++;
        if(g_mod_tick_sample_accum >= g_mod_samples_per_tick)
        {
            g_mod_tick_sample_accum = 0ul;
            MOD_AdvanceTick();
            g_mod_play_time_cs = (unsigned int)(g_mod_play_time_cs + (unsigned int)((100ul * g_mod_samples_per_tick) / MOD_OUTPUT_RATE));
        }
    }
}

void __attribute__((vector(_TIMER_3_VECTOR), interrupt(IPL5SOFT), nomips16)) MOD_Timer3_ISR(void)
{
    signed short left = 0;
    signed short right = 0;

    IFS0bits.T3IF = 0u;

    if(g_mod_audio_hw_active == 0u)
    {
        return;
    }

    if(MOD_AudioRingPop(&left,&right) == 0u)
    {
        g_mod_audio_underruns++;
        left = 0;
        right = 0;
    }

    MOD_OutputStereo(left,right);
}

static void MOD_AudioStart(void)
{
    volatile unsigned char dump;

    g_mod_spi2_brg_save = SPI2BRG;
    SPI2CONbits.ON = 0u;
    SPI2BRG = MOD_DAC_SPI_BRG;
    SPI2CONbits.MSTEN = 1u;
    SPI2CONbits.CKP = 0u;
    SPI2CONbits.CKE = 1u;
    SPI2CONbits.SMP = 1u;
    SPI2CONbits.MODE16 = 0u;
    SPI2CONbits.MODE32 = 0u;
    SPI2CONbits.ENHBUF = 0u;
    SPI2STATbits.SPIROV = 0u;
    SPI2CONbits.ON = 1u;
    RPG8Rbits.RPG8R = 0b0110;

    dump = SPI2BUF;
    (void)dump;

    MOD_DAC_WS_TRIS = 0;
    MOD_DAC_WS_LAT = 0;

    T3CON = 0u;
    TMR3 = 0u;
    PR3 = MOD_TIMER3_PR;
    IPC3bits.T3IP = 5u;
    IPC3bits.T3IS = 0u;
    IFS0bits.T3IF = 0u;
    IEC0bits.T3IE = 1u;
    T3CONbits.ON = 1u;

    g_mod_audio_hw_active = 1u;
}

static void MOD_AudioStop(void)
{
    IEC0bits.T3IE = 0u;
    T3CONbits.ON = 0u;
    IFS0bits.T3IF = 0u;
    if(g_mod_audio_hw_active != 0u)
    {
        SPI2BRG = g_mod_spi2_brg_save;
        MOD_DAC_WS_LAT = 0;
        g_mod_audio_hw_active = 0u;
    }
}

static void MOD_StopSongCore(unsigned char mark_finished)
{
    g_mod_state = MOD_PLAY_STOPPED;
    g_mod_tick = 0u;
    g_mod_tick_sample_accum = 0ul;
    g_mod_pending_jump_order = 0xFFu;
    g_mod_pending_break_row = 0xFFu;
    MOD_ClearVoices();
    if(mark_finished != 0u)
    {
        g_mod_song_finished = 1u;
    }
    else
    {
        g_mod_song_finished = 0u;
        g_mod_play_time_cs = 0u;
    }
}

static void MOD_StartSong(void)
{
    MOD_AudioRingReset();
    MOD_ClearVoices();
    g_mod_song_finished = 0u;
    g_mod_state = MOD_PLAY_PLAYING;
    g_mod_tick = 0u;
    g_mod_speed = g_mod_init_speed;
    g_mod_bpm = g_mod_init_bpm;
    g_mod_order = 0u;
    g_mod_row = 0u;
    g_mod_pending_jump_order = 0xFFu;
    g_mod_pending_break_row = 0xFFu;
    g_mod_samples_per_tick = MOD_CalcSamplesPerTick();
    g_mod_tick_sample_accum = 0ul;
    g_mod_play_time_cs = 0u;
    MOD_ProcessRow();
}

static void MOD_Button(unsigned int x,unsigned int y,unsigned int w,unsigned int h,const unsigned char *label,unsigned int active)
{
    unsigned int bg = (active != 0u) ? Blue : Dark_Grey;
    UI_FillRect(x,y,w,h,bg);
    UI_DrawFrame(x,y,w,h,White);
    UI_Text(label,x + 8u,y + 8u,1u,bg,White);
}

static void MOD_DrawStaticUI(void)
{
    UI_FillScreen(Black);
    UI_FillRect(0u,0u,UI_LCD_W,22u,Dark_Blue);
    UI_DrawHLine(0u,22u,UI_LCD_W,White);
    UI_Text((const unsigned char *)"MODULE PLAYER",8u,4u,1u,Dark_Blue,White);
    UI_Text((const unsigned char *)g_mod_song.title,8u,30u,1u,Black,White);
    UI_Text((const unsigned char *)"STATE:",8u,56u,1u,Black,White);
    UI_Text((const unsigned char *)"ORDER:",8u,78u,1u,Black,White);
    UI_Text((const unsigned char *)"ROW:",8u,100u,1u,Black,White);
    UI_Text((const unsigned char *)"PATTERN:",8u,122u,1u,Black,White);
    UI_Text((const unsigned char *)"SPD/BPM:",8u,144u,1u,Black,White);
    UI_Text((const unsigned char *)"TIME:",8u,166u,1u,Black,White);

    MOD_Button(MOD_BTN_BACK_X,MOD_BTN_Y,MOD_BTN_W,MOD_BTN_H,(const unsigned char *)"BACK",0u);
    MOD_Button(MOD_BTN_PREV_X,MOD_BTN_Y,MOD_BTN_W,MOD_BTN_H,(const unsigned char *)"PREV",0u);
    MOD_Button(MOD_BTN_PLAY_X,MOD_BTN_Y,MOD_BTN_W,MOD_BTN_H,(const unsigned char *)"PLAY",0u);
    MOD_Button(MOD_BTN_STOP_X,MOD_BTN_Y,MOD_BTN_W,MOD_BTN_H,(const unsigned char *)"STOP",0u);
    MOD_Button(MOD_BTN_NEXT_X,MOD_BTN_Y,MOD_BTN_W,MOD_BTN_H,(const unsigned char *)"NEXT",0u);
    MOD_Button(MOD_RAND_X,MOD_RAND_Y,MOD_RAND_W,MOD_RAND_H,(const unsigned char *)"RAND",g_mod_rand_mode);
    UI_DrawFooter((const unsigned char *)"Touch buttons. Browser returns with BACK");

    g_mod_last_ui_state = 0xFFFFu;
    g_mod_last_ui_order = 0xFFFFu;
    g_mod_last_ui_row = 0xFFFFu;
    g_mod_last_ui_pattern = 0xFFFFu;
    g_mod_last_ui_bpm = 0xFFFFu;
    g_mod_last_ui_speed = 0xFFFFu;
    g_mod_last_ui_time_cs = 0xFFFFFFFFul;
}

static void MOD_DrawDynamicUI(void)
{
    char buf[16];
    unsigned int m;
    unsigned int s;
    unsigned char pattern;

    pattern = g_mod_song.orders[g_mod_order];
    if(g_mod_last_ui_state != g_mod_state)
    {
        UI_FillRect(92u,56u,120u,16u,Black);
        if(g_mod_state == MOD_PLAY_PLAYING) UI_Text((const unsigned char *)"PLAYING",92u,56u,1u,Black,White);
        else if(g_mod_state == MOD_PLAY_PAUSED) UI_Text((const unsigned char *)"PAUSED",92u,56u,1u,Black,White);
        else if(g_mod_state == MOD_PLAY_STOPPED) UI_Text((const unsigned char *)"STOPPED",92u,56u,1u,Black,White);
        else UI_Text((const unsigned char *)"ERROR",92u,56u,1u,Black,White);
        MOD_Button(MOD_BTN_PLAY_X,MOD_BTN_Y,MOD_BTN_W,MOD_BTN_H,(g_mod_state == MOD_PLAY_PLAYING) ? (const unsigned char *)"PAUSE" : (const unsigned char *)"PLAY",0u);
        g_mod_last_ui_state = g_mod_state;
    }

    if(g_mod_last_ui_order != g_mod_order)
    {
        UI_FillRect(92u,78u,80u,16u,Black);
        tostring3((unsigned long)g_mod_order,buf);
        UI_Text((const unsigned char *)buf,92u,78u,1u,Black,White);
        g_mod_last_ui_order = g_mod_order;
    }

    if(g_mod_last_ui_row != g_mod_row)
    {
        UI_FillRect(92u,100u,80u,16u,Black);
        tostring3((unsigned long)g_mod_row,buf);
        UI_Text((const unsigned char *)buf,92u,100u,1u,Black,White);
        g_mod_last_ui_row = g_mod_row;
    }

    if(g_mod_last_ui_pattern != pattern)
    {
        UI_FillRect(92u,122u,80u,16u,Black);
        tostring3((unsigned long)pattern,buf);
        UI_Text((const unsigned char *)buf,92u,122u,1u,Black,White);
        g_mod_last_ui_pattern = pattern;
    }

    if((g_mod_last_ui_speed != g_mod_speed) || (g_mod_last_ui_bpm != g_mod_bpm))
    {
        UI_FillRect(92u,144u,120u,16u,Black);
        tostring3((unsigned long)g_mod_speed,buf);
        UI_Text((const unsigned char *)buf,92u,144u,1u,Black,White);
        UI_Text((const unsigned char *)"/",112u,144u,1u,Black,White);
        tostring3((unsigned long)g_mod_bpm,buf);
        UI_Text((const unsigned char *)buf,122u,144u,1u,Black,White);
        g_mod_last_ui_speed = g_mod_speed;
        g_mod_last_ui_bpm = g_mod_bpm;
    }

    if((g_mod_last_ui_time_cs / 100u) != (g_mod_play_time_cs / 100u))
    {
        UI_FillRect(92u,166u,120u,16u,Black);
        m = g_mod_play_time_cs / 6000u;
        s = (g_mod_play_time_cs / 100u) % 60u;
        tostring3((unsigned long)m,buf);
        UI_Text((const unsigned char *)buf,92u,166u,1u,Black,White);
        UI_Text((const unsigned char *)":",104u,166u,1u,Black,White);
        if(s < 10u) UI_Text((const unsigned char *)"0",114u,166u,1u,Black,White);
        tostring3((unsigned long)s,buf);
        UI_Text((const unsigned char *)buf,(s < 10u) ? 124u : 114u,166u,1u,Black,White);
        g_mod_last_ui_time_cs = (g_mod_play_time_cs / 100u) * 100u;
    }

}

static unsigned int MOD_HitButton(unsigned int x,unsigned int y)
{
    if((x >= MOD_RAND_X) && (x < (MOD_RAND_X + MOD_RAND_W)) && (y >= MOD_RAND_Y) && (y < (MOD_RAND_Y + MOD_RAND_H))) return 6u;
    if((y >= MOD_BTN_Y) && (y < (MOD_BTN_Y + MOD_BTN_H)))
    {
        if((x >= MOD_BTN_BACK_X) && (x < (MOD_BTN_BACK_X + MOD_BTN_W))) return 1u;
        if((x >= MOD_BTN_PREV_X) && (x < (MOD_BTN_PREV_X + MOD_BTN_W))) return 2u;
        if((x >= MOD_BTN_PLAY_X) && (x < (MOD_BTN_PLAY_X + MOD_BTN_W))) return 3u;
        if((x >= MOD_BTN_STOP_X) && (x < (MOD_BTN_STOP_X + MOD_BTN_W))) return 4u;
        if((x >= MOD_BTN_NEXT_X) && (x < (MOD_BTN_NEXT_X + MOD_BTN_W))) return 5u;
    }
    return 0u;
}

static unsigned int MOD_FindAdjacentModuleEntry(unsigned int current,int direction)
{
    unsigned int total;
    unsigned int step;
    unsigned int idx;

    total = g_browser_entry_count;
    if(total == 0u) return 0u;
    if((current < 1u) || (current > total)) current = 1u;

    idx = current;
    for(step = 0u; step < total; step++)
    {
        if(direction < 0)
        {
            if(idx > 1u) idx--;
            else idx = total;
        }
        else
        {
            idx++;
            if(idx > total) idx = 1u;
        }

        if(idx == current) break;
        if(FS_Get_Entry_Type(idx) == VFS_TYPE_MOD) return idx;
    }

    return 0u;
}

static unsigned int MOD_FindRandomModuleEntry(unsigned int current)
{
    unsigned int total;
    unsigned int start;
    unsigned int i;
    unsigned int idx;

    total = g_browser_entry_count;
    if(total == 0u) return 0u;
    start = (unsigned int)((MOD_CoreTimerGet() % (unsigned int)total) + 1u);

    for(i = 0u; i < total; i++)
    {
        idx = start + i;
        while(idx > total) idx -= total;
        if(idx == current) continue;
        if(FS_Get_Entry_Type(idx) == VFS_TYPE_MOD) return idx;
    }

    if((current >= 1u) && (current <= total) && (FS_Get_Entry_Type(current) == VFS_TYPE_MOD)) return current;
    return 0u;
}

static unsigned int MOD_FindAutoNextModuleEntry(unsigned int current)
{
    if(g_mod_rand_mode != 0u)
    {
        return MOD_FindRandomModuleEntry(current);
    }
    return MOD_FindAdjacentModuleEntry(current,1);
}

static unsigned char MOD_SwitchToEntry(unsigned int entry)
{
    MOD_AudioStop();
    g_mod_selected_entry = entry;

    if(MOD_LoadCurrentFile(entry) == 0u)
    {
        MOD_ReleaseWorkMemory();
        return 0u;
    }

    MOD_StartSong();
    MOD_DrawStaticUI();
    MOD_DrawDynamicUI();
    MOD_TaskAudio();
    MOD_TaskAudio();
    MOD_TaskAudio();
    MOD_AudioStart();
    return 1u;
}

static void MOD_DoButton(unsigned int btn,unsigned char *done)
{
    unsigned int entry;
    if(btn == 1u)
    {
        *done = 1u;
    }
    else if(btn == 2u)
    {
        entry = MOD_FindAdjacentModuleEntry(g_mod_selected_entry,-1);
        if(entry != 0u)
        {
            if(MOD_SwitchToEntry(entry) == 0u)
            {
                MOD_ShowErrorAndWait();
                *done = 1u;
            }
        }
    }
    else if(btn == 3u)
    {
        if(g_mod_state == MOD_PLAY_PLAYING) g_mod_state = MOD_PLAY_PAUSED;
        else if(g_mod_state == MOD_PLAY_PAUSED) g_mod_state = MOD_PLAY_PLAYING;
        else if(g_mod_state == MOD_PLAY_STOPPED) MOD_StartSong();
    }
    else if(btn == 4u)
    {
        MOD_StopSongCore(0u);
        g_mod_order = 0u;
        g_mod_row = 0u;
    }
    else if(btn == 5u)
    {
        if(g_mod_rand_mode != 0u) entry = MOD_FindRandomModuleEntry(g_mod_selected_entry);
        else entry = MOD_FindAdjacentModuleEntry(g_mod_selected_entry,1);
        if(entry != 0u)
        {
            if(MOD_SwitchToEntry(entry) == 0u)
            {
                MOD_ShowErrorAndWait();
                *done = 1u;
            }
        }
    }
    else if(btn == 6u)
    {
        g_mod_rand_mode ^= 1u;
        MOD_Button(MOD_RAND_X,MOD_RAND_Y,MOD_RAND_W,MOD_RAND_H,(const unsigned char *)"RAND",g_mod_rand_mode);
    }
}

static void MOD_TaskTouch(unsigned char *done)
{
    unsigned int tx;
    unsigned int ty;
    unsigned int btn;

    if(Touch_ReadPoint(&tx,&ty) != 0u)
    {
        g_mod_touch_last = 1u;
        g_mod_touch_last_x = tx;
        g_mod_touch_last_y = ty;
        g_mod_btn_down_now = MOD_HitButton(tx,ty);
        if((g_mod_btn_down == 0u) && (g_mod_btn_down_now != 0u))
        {
            g_mod_btn_down = g_mod_btn_down_now;
            btn = g_mod_btn_down;
            if(btn != 0u)
            {
                if(btn == 3u) MOD_Button(MOD_BTN_PLAY_X,MOD_BTN_Y,MOD_BTN_W,MOD_BTN_H,(g_mod_state == MOD_PLAY_PLAYING) ? (const unsigned char *)"PAUSE" : (const unsigned char *)"PLAY",1u);
                else if(btn == 1u) MOD_Button(MOD_BTN_BACK_X,MOD_BTN_Y,MOD_BTN_W,MOD_BTN_H,(const unsigned char *)"BACK",1u);
                else if(btn == 2u) MOD_Button(MOD_BTN_PREV_X,MOD_BTN_Y,MOD_BTN_W,MOD_BTN_H,(const unsigned char *)"PREV",1u);
                else if(btn == 4u) MOD_Button(MOD_BTN_STOP_X,MOD_BTN_Y,MOD_BTN_W,MOD_BTN_H,(const unsigned char *)"STOP",1u);
                else if(btn == 5u) MOD_Button(MOD_BTN_NEXT_X,MOD_BTN_Y,MOD_BTN_W,MOD_BTN_H,(const unsigned char *)"NEXT",1u);
                else if(btn == 6u) MOD_Button(MOD_RAND_X,MOD_RAND_Y,MOD_RAND_W,MOD_RAND_H,(const unsigned char *)"RAND",1u);
            }
        }
        return;
    }

    if(g_mod_touch_last != 0u)
    {
        btn = MOD_HitButton(g_mod_touch_last_x,g_mod_touch_last_y);
        if((btn != 0u) && (btn == g_mod_btn_down))
        {
            MOD_DoButton(btn,done);
        }

        MOD_Button(MOD_BTN_BACK_X,MOD_BTN_Y,MOD_BTN_W,MOD_BTN_H,(const unsigned char *)"BACK",0u);
        MOD_Button(MOD_BTN_PREV_X,MOD_BTN_Y,MOD_BTN_W,MOD_BTN_H,(const unsigned char *)"PREV",0u);
        MOD_Button(MOD_BTN_PLAY_X,MOD_BTN_Y,MOD_BTN_W,MOD_BTN_H,(g_mod_state == MOD_PLAY_PLAYING) ? (const unsigned char *)"PAUSE" : (const unsigned char *)"PLAY",0u);
        MOD_Button(MOD_BTN_STOP_X,MOD_BTN_Y,MOD_BTN_W,MOD_BTN_H,(const unsigned char *)"STOP",0u);
        MOD_Button(MOD_BTN_NEXT_X,MOD_BTN_Y,MOD_BTN_W,MOD_BTN_H,(const unsigned char *)"NEXT",0u);
        MOD_Button(MOD_RAND_X,MOD_RAND_Y,MOD_RAND_W,MOD_RAND_H,(const unsigned char *)"RAND",g_mod_rand_mode);

        g_mod_touch_last = 0u;
        g_mod_btn_down = 0u;
        g_mod_btn_down_now = 0u;
    }
}

static void MOD_TaskAudio(void)
{
    unsigned int level;
    unsigned int produced = 0u;
    signed short left;
    signed short right;

    level = MOD_AudioRingLevel();
    while((level < MOD_AUDIO_FILL_TARGET) && (produced < MOD_AUDIO_FILL_BURST))
    {
        MOD_MixFrame(&left,&right);
        if(MOD_AudioRingPush(left,right) == 0u)
        {
            break;
        }
        produced++;
        level++;
    }
}

static void MOD_ShowErrorAndWait(void)
{
    UI_FillScreen(Black);
    UI_DrawCenteredMessage((const unsigned char *)"MODULE PLAYER ERROR",84u,Black,White);
    UI_DrawCenteredMessage((const unsigned char *)g_mod_error_text,112u,Black,White);
    UI_DrawFooter((const unsigned char *)"Tap to return");
    while(1)
    {
        USBH_Service();
        if(Touch_ReadPoint(&g_mod_touch_last_x,&g_mod_touch_last_y) != 0u)
        {
            while(Touch_ReadPoint(&g_mod_touch_last_x,&g_mod_touch_last_y) != 0u)
            {
                USBH_Service();
            }
            break;
        }
    }
}

static unsigned int MOD_IsUIDirty(void)
{
    unsigned char pattern = g_mod_song.orders[g_mod_order];
    if(g_mod_last_ui_state != g_mod_state) return 1u;
    if(g_mod_last_ui_order != g_mod_order) return 1u;
    if(g_mod_last_ui_row != g_mod_row) return 1u;
    if(g_mod_last_ui_pattern != pattern) return 1u;
    if(g_mod_last_ui_speed != g_mod_speed) return 1u;
    if(g_mod_last_ui_bpm != g_mod_bpm) return 1u;
    if((g_mod_last_ui_time_cs / 100u) != (g_mod_play_time_cs / 100u)) return 1u;
    return 0u;
}

static unsigned int MOD_GetUIRefreshTicks(void)
{
    if(g_mod_state == MOD_PLAY_PLAYING) return MOD_UI_REFRESH_PLAY_TICKS;
    return MOD_UI_REFRESH_IDLE_TICKS;
}

static unsigned int MOD_GetTouchTicks(void)
{
    if(g_mod_state == MOD_PLAY_PLAYING) return MOD_TOUCH_PLAY_TICKS;
    return MOD_TOUCH_IDLE_TICKS;
}

static void MOD_PlayerScreen(unsigned int entry)
{
    unsigned char done = 0u;
    unsigned int now;
    unsigned int ui_next;
    unsigned int usb_next;
    unsigned int next_entry;
    unsigned int touch_next;

    if(MOD_SwitchToEntry(entry) == 0u)
    {
        MOD_ShowErrorAndWait();
        print = 0u;
        return;
    }

    now = MOD_CoreTimerGet();
    ui_next = now + MOD_GetUIRefreshTicks();
    usb_next = now + MOD_USB_SERVICE_TICKS;
    touch_next = now;

    while(done == 0u)
    {
        MOD_TaskAudio();
        now = MOD_CoreTimerGet();
        if(MOD_TimeReached(now,touch_next) != 0u)
        {
            MOD_TaskTouch(&done);
            touch_next = now + MOD_GetTouchTicks();
        }
        MOD_TaskAudio();

        if((done == 0u) && (g_mod_song_finished != 0u))
        {
            g_mod_song_finished = 0u;
            next_entry = MOD_FindAutoNextModuleEntry(g_mod_selected_entry);
            if(next_entry != 0u)
            {
                if(MOD_SwitchToEntry(next_entry) == 0u)
                {
                    MOD_ShowErrorAndWait();
                    done = 1u;
                }
                now = MOD_CoreTimerGet();
                ui_next = now + MOD_GetUIRefreshTicks();
                usb_next = now + MOD_USB_SERVICE_TICKS;
                touch_next = now;
                continue;
            }
        }

        now = MOD_CoreTimerGet();
        if(MOD_TimeReached(now,usb_next) != 0u)
        {
            USBH_Service();
            if(USBH_IsReady() == 0u)
            {
                MOD_SetError("USB DISCONNECTED");
                break;
            }
            usb_next = now + MOD_USB_SERVICE_TICKS;
        }

        if(MOD_TimeReached(now,ui_next) != 0u)
        {
            if(MOD_IsUIDirty() != 0u)
            {
                MOD_DrawDynamicUI();
            }
            ui_next = now + MOD_GetUIRefreshTicks();
        }
    }

    MOD_AudioStop();
    MOD_ReleaseWorkMemory();
    while(Touch_ReadPoint(&g_mod_touch_last_x,&g_mod_touch_last_y) != 0u)
    {
        USBH_Service();
    }
    print = 0u;
}

#endif
