#ifndef AUDIO_FILE_PLAYER_H
#define AUDIO_FILE_PLAYER_H

#define AFP_TYPE_NONE        0u
#define AFP_TYPE_WAV         1u
#define AFP_TYPE_MP3         2u

#define AFP_STATE_STOPPED    0u
#define AFP_STATE_PLAYING    1u
#define AFP_STATE_PAUSED     2u
#define AFP_STATE_ERROR      3u

#define AFP_STREAM_BUF_SIZE_MAX  131072u
#define AFP_MAX_READ_BLOCKS       48u
#define AFP_PCM_FRAME_CHUNK        1152u
#define AFP_PCM_QUEUE_FRAMES_MAX   (AFP_PCM_FRAME_CHUNK * 6u)
#define AFP_PCM_QUEUE_SAMPLES_MAX  (AFP_PCM_QUEUE_FRAMES_MAX * 2u)
#define AFP_PCM_STATIC_FRAMES      (AFP_PCM_FRAME_CHUNK * 6u)
/* Use the same core timer basis as the stable MOD player path. */
#define AFP_UI_REFRESH_IDLE_TICKS     (MOD_CORE_TIMER_HZ / 4u)
#define AFP_UI_REFRESH_PLAY_TICKS     (MOD_CORE_TIMER_HZ)
#define AFP_USB_SERVICE_TICKS         (MOD_CORE_TIMER_HZ / 100u)
#define AFP_MP3_UI_REFRESH_IDLE_TICKS (MOD_CORE_TIMER_HZ / 4u)
#define AFP_MP3_UI_REFRESH_PLAY_TICKS (MOD_CORE_TIMER_HZ)
#define AFP_MP3_USB_SERVICE_TICKS     (MOD_CORE_TIMER_HZ / 180u)
#define AFP_MP3_TOUCH_IDLE_TICKS      (MOD_CORE_TIMER_HZ / 120u)
#define AFP_MP3_TOUCH_PLAY_TICKS      (MOD_CORE_TIMER_HZ / 90u)
#define AFP_MP3_STREAM_MIN_MAX        16384u
#define AFP_MP3_SAFE_LEVEL            (MOD_AUDIO_FILL_TARGET - 256u)
#define AFP_MP3_RENDER_BUDGET         12u

#define AFP_BTN_Y            196u
#define AFP_BTN_H             32u
#define AFP_BTN_W             56u
#define AFP_BTN_GAP            6u
#define AFP_BTN_BACK_X         8u
#define AFP_BTN_PREV_X       (AFP_BTN_BACK_X + AFP_BTN_W + AFP_BTN_GAP)
#define AFP_BTN_PLAY_X       (AFP_BTN_PREV_X + AFP_BTN_W + AFP_BTN_GAP)
#define AFP_BTN_STOP_X       (AFP_BTN_PLAY_X + AFP_BTN_W + AFP_BTN_GAP)
#define AFP_BTN_NEXT_X       (AFP_BTN_STOP_X + AFP_BTN_W + AFP_BTN_GAP)
#define AFP_RAND_X          250u
#define AFP_RAND_Y           30u
#define AFP_RAND_W           60u
#define AFP_RAND_H           24u

#define AFP_FLAG_WAV_16BIT    0x01u
#define AFP_FLAG_WAV_STEREO   0x02u

#define MINIMP3_ONLY_MP3
#define MINIMP3_IMPLEMENTATION
#include "minimp3.h"

static unsigned char g_afp_type = AFP_TYPE_NONE;
static unsigned char g_afp_state = AFP_STATE_STOPPED;
static unsigned char g_afp_touch_last = 0u;
static unsigned int g_afp_touch_last_x = 0u;
static unsigned int g_afp_touch_last_y = 0u;
static unsigned int g_afp_btn_down = 0u;
static unsigned int g_afp_btn_down_now = 0u;
static unsigned int g_afp_selected_entry = 0u;
static unsigned int g_afp_last_ui_type = 0xFFFFu;
static unsigned int g_afp_last_ui_state = 0xFFFFu;
static unsigned int g_afp_last_ui_rate = 0xFFFFu;
static unsigned int g_afp_last_ui_ch = 0xFFFFu;
static unsigned int g_afp_last_ui_bits = 0xFFFFu;
static unsigned long g_afp_last_ui_time_cs = 0xFFFFFFFFul;
static unsigned int g_afp_src_hz = 0u;
static unsigned int g_afp_src_channels = 0u;
static unsigned int g_afp_src_bits = 0u;
static unsigned int g_afp_flags = 0u;
static unsigned long g_afp_data_offset = 0ul;
static unsigned long g_afp_data_size = 0ul;
static unsigned long g_afp_data_pos = 0ul;
static unsigned long g_afp_stream_file_pos = 0ul;
static unsigned int g_afp_stream_off = 0u;
static unsigned int g_afp_stream_len = 0u;
static unsigned char g_afp_stream_eof = 0u;
static unsigned char g_afp_finished = 0u;
static unsigned char g_afp_error_text[40];
static unsigned char *g_afp_stream_buf = 0;
static signed short *g_afp_pcm = 0;
static unsigned char g_afp_pcm_is_static = 0u;
static unsigned int g_afp_stream_cap = 0u;
static unsigned int g_afp_pcm_cap_frames = 0u;
static unsigned int g_afp_mp3_stream_min = 8192u;
static unsigned int g_afp_pcm_frames = 0u;
static unsigned long g_afp_pcm_phase_q16 = 0ul;
static unsigned long g_afp_step_q16 = (1ul << 16);
static unsigned long g_afp_play_time_cs = 0ul;
static unsigned long g_afp_out_sample_accum = 0ul;
static unsigned long g_afp_rand_seed = 0x13579BDFul;
static unsigned char g_afp_rand_mode = 0u;
static mp3dec_t g_afp_mp3d;

static void AFP_SetError(const char *txt);
static void AFP_FreeBuffers(void);

static unsigned char AFP_AllocBuffers(void)
{
    if((g_afp_stream_buf != 0) && (g_afp_pcm != 0))
    {
        g_afp_mp3_stream_min = 8192u;
        return 1u;
    }

    AFP_FreeBuffers();

    if(PlayerSharedAcquire(PLAYER_MEM_OWNER_MP3) == 0u)
    {
        AFP_SetError("PLAYER BUSY");
        return 0u;
    }

    g_afp_stream_buf = g_player_shared_big.mp3_stream;
    g_afp_stream_cap = AFP_STREAM_BUF_SIZE_MAX;
    g_afp_mp3_stream_min = 8192u;
    g_afp_pcm = g_player_shared_small.mp3_pcm;
    g_afp_pcm_is_static = 1u;
    g_afp_pcm_cap_frames = AFP_PCM_STATIC_FRAMES;
    return 1u;
}

static void AFP_FreeBuffers(void)
{
    g_afp_stream_buf = 0;
    g_afp_pcm = 0;
    g_afp_pcm_is_static = 0u;
    g_afp_stream_cap = 0u;
    g_afp_pcm_cap_frames = 0u;
    g_afp_mp3_stream_min = 8192u;
    PlayerSharedRelease(PLAYER_MEM_OWNER_MP3);
}

static void AFP_ResetState(void)
{
    g_afp_type = AFP_TYPE_NONE;
    g_afp_state = AFP_STATE_STOPPED;
    g_afp_touch_last = 0u;
    g_afp_btn_down = 0u;
    g_afp_btn_down_now = 0u;
    g_afp_src_hz = 0u;
    g_afp_src_channels = 0u;
    g_afp_src_bits = 0u;
    g_afp_flags = 0u;
    g_afp_data_offset = 0ul;
    g_afp_data_size = 0ul;
    g_afp_data_pos = 0ul;
    g_afp_stream_file_pos = 0ul;
    g_afp_stream_off = 0u;
    g_afp_stream_len = 0u;
    g_afp_stream_eof = 0u;
    g_afp_finished = 0u;
    g_afp_pcm_frames = 0u;
    g_afp_pcm_phase_q16 = 0ul;
    g_afp_step_q16 = (1ul << 16);
    g_afp_play_time_cs = 0ul;
    g_afp_out_sample_accum = 0ul;
    g_afp_last_ui_type = 0xFFFFu;
    g_afp_last_ui_state = 0xFFFFu;
    g_afp_last_ui_rate = 0xFFFFu;
    g_afp_last_ui_ch = 0xFFFFu;
    g_afp_last_ui_bits = 0xFFFFu;
    g_afp_last_ui_time_cs = 0xFFFFFFFFul;
    g_afp_error_text[0] = 0u;
    mp3dec_init(&g_afp_mp3d);
}

static void AFP_SetError(const char *txt)
{
    unsigned int i = 0u;
    while((txt[i] != 0) && (i < (sizeof(g_afp_error_text) - 1u)))
    {
        g_afp_error_text[i] = (unsigned char)txt[i];
        i++;
    }
    g_afp_error_text[i] = 0u;
    g_afp_state = AFP_STATE_ERROR;
}

static unsigned char AFP_IsAudioType(unsigned char type)
{
    if(type == VFS_TYPE_WAV) return 1u;
    if(type == VFS_TYPE_MP3) return 1u;
    return 0u;
}

static unsigned int AFP_MapPosToSector(unsigned long pos,unsigned long *sector,unsigned int *offset)
{
    if(g_current_file.fs_type == FS_TYPE_FAT32)
    {
        return (unsigned int)FS_FAT32_MapPos(pos,sector,offset);
    }
    if(g_current_file.fs_type == FS_TYPE_EXFAT)
    {
        return (unsigned int)FS_EXFAT_MapPos(pos,sector,offset);
    }
    if(g_current_file.fs_type == FS_TYPE_NTFS)
    {
        return (unsigned int)FS_NTFS_MapPos(pos,sector,offset);
    }
    return 0u;
}

static unsigned long AFP_RandNext(void)
{
    g_afp_rand_seed ^= (unsigned long)MOD_CoreTimerGet();
    g_afp_rand_seed = (g_afp_rand_seed * 1664525ul) + 1013904223ul;
    return g_afp_rand_seed;
}

static unsigned int AFP_FindAdjacentEntry(unsigned int current,int direction)
{
    unsigned int total;
    unsigned int step;
    unsigned int idx;
    unsigned char type;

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
        type = FS_Get_Entry_Type(idx);
        if(AFP_IsAudioType(type) != 0u) return idx;
    }

    return 0u;
}

static unsigned int AFP_FindRandomEntry(unsigned int current)
{
    unsigned int total;
    unsigned int start;
    unsigned int i;
    unsigned int idx;
    unsigned char type;

    total = g_browser_entry_count;
    if(total == 0u) return 0u;
    start = (unsigned int)(AFP_RandNext() % (unsigned long)total) + 1u;

    for(i = 0u; i < total; i++)
    {
        idx = start + i;
        while(idx > total) idx -= total;
        if(idx == current) continue;
        type = FS_Get_Entry_Type(idx);
        if(AFP_IsAudioType(type) != 0u) return idx;
    }

    type = FS_Get_Entry_Type(current);
    if(AFP_IsAudioType(type) != 0u) return current;
    return 0u;
}

static unsigned int AFP_FindAutoNextEntry(unsigned int current)
{
    if(g_afp_rand_mode != 0u)
    {
        return AFP_FindRandomEntry(current);
    }
    return AFP_FindAdjacentEntry(current,1);
}

static unsigned char AFP_ReadRange(unsigned long pos,unsigned char *dst,unsigned int count)
{
    unsigned long sector;
    unsigned long next_sector;
    unsigned int offset;
    unsigned int next_offset;
    unsigned int chunk;
    unsigned int blocks;

    if((g_current_file.valid == 0u) || ((pos + (unsigned long)count) > g_current_file.size))
    {
        return 0u;
    }

    if(g_current_file.resident != 0u)
    {
        if((pos + (unsigned long)count) > (unsigned long)g_current_file.resident_size)
        {
            return 0u;
        }
        memcpy(dst,&g_current_file.resident_buffer[pos],count);
        return 1u;
    }

    while(count != 0u)
    {
        if(AFP_MapPosToSector(pos,&sector,&offset) == 0u) return 0u;

        if((offset == 0u) && (count >= 512u))
        {
            blocks = 1u;
            while((count >= (unsigned int)((blocks + 1u) * 512u)) && (blocks < AFP_MAX_READ_BLOCKS))
            {
                if(AFP_MapPosToSector(pos + ((unsigned long)blocks * 512ul),&next_sector,&next_offset) == 0u) break;
                if((next_offset != 0u) || (next_sector != (sector + (unsigned long)blocks))) break;
                blocks++;
            }

            if(blocks > 1u)
            {
                Read_Buffers(sector,blocks,dst);
                dst += (unsigned long)blocks * 512ul;
                pos += (unsigned long)blocks * 512ul;
                count -= (unsigned int)(blocks * 512u);
                continue;
            }
        }

        if((g_current_file.sector_cache_valid == 0u) || (g_current_file.cached_sector_number != sector))
        {
            Read_Buffer(sector,g_current_file.sector_buffer);
            g_current_file.cached_sector_number = sector;
            g_current_file.sector_cache_valid = 1u;
        }

        chunk = 512u - offset;
        if(chunk > count) chunk = count;
        memcpy(dst,&g_current_file.sector_buffer[offset],chunk);
        dst += chunk;
        pos += (unsigned long)chunk;
        count -= chunk;
    }

    return 1u;
}


static unsigned long AFP_StreamEndPos(void)
{
    if(g_afp_type == AFP_TYPE_WAV)
    {
        return g_afp_data_offset + g_afp_data_size;
    }
    return FS_Get_CurrentFile_Size();
}

static unsigned int AFP_StreamAvail(void)
{
    return (unsigned int)(g_afp_stream_len - g_afp_stream_off);
}

static void AFP_StreamCompact(void)
{
    unsigned int avail;
    if(g_afp_stream_off == 0u) return;
    avail = AFP_StreamAvail();
    if(avail != 0u)
    {
        memmove(g_afp_stream_buf,&g_afp_stream_buf[g_afp_stream_off],avail);
    }
    g_afp_stream_off = 0u;
    g_afp_stream_len = avail;
}

static unsigned char AFP_StreamFillMore(void)
{
    unsigned int room;
    unsigned int want;
    unsigned long remain;

    if(g_afp_stream_eof != 0u) return 1u;
    if(g_afp_stream_off >= (g_afp_stream_cap * 3u / 4u)) AFP_StreamCompact();
    if(g_afp_stream_len >= g_afp_stream_cap) return 1u;

    room = (unsigned int)(g_afp_stream_cap - g_afp_stream_len);
    if(g_afp_stream_file_pos >= AFP_StreamEndPos())
    {
        g_afp_stream_eof = 1u;
        return 1u;
    }
    remain = AFP_StreamEndPos() - g_afp_stream_file_pos;
    if(remain == 0ul)
    {
        g_afp_stream_eof = 1u;
        return 1u;
    }

    want = room;
    if((unsigned long)want > remain) want = (unsigned int)remain;
    if(want == 0u)
    {
        g_afp_stream_eof = 1u;
        return 1u;
    }

    if(AFP_ReadRange(g_afp_stream_file_pos,&g_afp_stream_buf[g_afp_stream_len],want) == 0u)
    {
        return 0u;
    }
    g_afp_stream_len = (unsigned int)(g_afp_stream_len + want);
    g_afp_stream_file_pos += (unsigned long)want;
    if(g_afp_stream_file_pos >= FS_Get_CurrentFile_Size()) g_afp_stream_eof = 1u;
    return 1u;
}

static unsigned char AFP_StreamEnsure(unsigned int min_bytes)
{
    unsigned int last_avail;
    while(AFP_StreamAvail() < min_bytes)
    {
        last_avail = AFP_StreamAvail();
        if(AFP_StreamFillMore() == 0u) return 0u;
        if(g_afp_stream_eof != 0u)
        {
            if(AFP_StreamAvail() == last_avail) break;
        }
        if(AFP_StreamAvail() == last_avail) break;
    }
    return 1u;
}

static unsigned long AFP_ReadLE32_Local(const unsigned char *p)
{
    return ((unsigned long)p[0]) |
           (((unsigned long)p[1]) << 8) |
           (((unsigned long)p[2]) << 16) |
           (((unsigned long)p[3]) << 24);
}

static unsigned int AFP_ReadLE16_Local(const unsigned char *p)
{
    return (unsigned int)(((unsigned int)p[0]) | (((unsigned int)p[1]) << 8));
}

static void AFP_SetRate(unsigned int hz)
{
    unsigned long step;
    if(hz == 0u) hz = (unsigned int)MOD_OUTPUT_RATE;
    g_afp_src_hz = hz;
    step = ((unsigned long)hz << 16) / MOD_OUTPUT_RATE;
    if(step == 0ul) step = 1ul;
    g_afp_step_q16 = step;
}

static unsigned char AFP_ParseWAV(void)
{
    unsigned char hdr[12];
    unsigned long pos;
    unsigned long file_size;
    unsigned int fmt_channels = 0u;
    unsigned int fmt_bits = 0u;
    unsigned int fmt_code = 0u;
    unsigned int fmt_hz = 0u;
    unsigned char got_fmt = 0u;
    unsigned char got_data = 0u;
    unsigned char chunk[8];
    unsigned long chunk_size;

    file_size = FS_Get_CurrentFile_Size();
    if(file_size < 44ul)
    {
        AFP_SetError("BAD WAV");
        return 0u;
    }

    if(AFP_ReadRange(0ul,hdr,12u) == 0u)
    {
        AFP_SetError("WAV READ FAIL");
        return 0u;
    }

    if((hdr[0] != 'R') || (hdr[1] != 'I') || (hdr[2] != 'F') || (hdr[3] != 'F') ||
       (hdr[8] != 'W') || (hdr[9] != 'A') || (hdr[10] != 'V') || (hdr[11] != 'E'))
    {
        AFP_SetError("NOT WAV");
        return 0u;
    }

    pos = 12ul;
    while((pos + 8ul) <= file_size)
    {
        if(AFP_ReadRange(pos,chunk,8u) == 0u)
        {
            AFP_SetError("WAV CHUNK FAIL");
            return 0u;
        }
        chunk_size = AFP_ReadLE32_Local(&chunk[4]);
        pos += 8ul;

        if((chunk[0] == 'f') && (chunk[1] == 'm') && (chunk[2] == 't') && (chunk[3] == ' '))
        {
            unsigned char fmtbuf[16];
            if(chunk_size < 16ul)
            {
                AFP_SetError("BAD WAV FMT");
                return 0u;
            }
            if(AFP_ReadRange(pos,fmtbuf,16u) == 0u)
            {
                AFP_SetError("WAV FMT FAIL");
                return 0u;
            }
            fmt_code = AFP_ReadLE16_Local(&fmtbuf[0]);
            fmt_channels = AFP_ReadLE16_Local(&fmtbuf[2]);
            fmt_hz = (unsigned int)AFP_ReadLE32_Local(&fmtbuf[4]);
            fmt_bits = AFP_ReadLE16_Local(&fmtbuf[14]);
            got_fmt = 1u;
        }
        else if((chunk[0] == 'd') && (chunk[1] == 'a') && (chunk[2] == 't') && (chunk[3] == 'a'))
        {
            g_afp_data_offset = pos;
            g_afp_data_size = chunk_size;
            got_data = 1u;
        }

        pos += chunk_size;
        if((chunk_size & 1ul) != 0ul) pos++;
        if((got_fmt != 0u) && (got_data != 0u)) break;
    }

    if((got_fmt == 0u) || (got_data == 0u))
    {
        AFP_SetError("WAV CHUNKS MISS");
        return 0u;
    }
    if(fmt_code != 1u)
    {
        AFP_SetError("WAV PCM ONLY");
        return 0u;
    }
    if((fmt_channels != 1u) && (fmt_channels != 2u))
    {
        AFP_SetError("WAV CH BAD");
        return 0u;
    }
    if((fmt_bits != 8u) && (fmt_bits != 16u))
    {
        AFP_SetError("WAV BITS BAD");
        return 0u;
    }
    if((fmt_hz < 8000u) || (fmt_hz > 48000u))
    {
        AFP_SetError("WAV RATE BAD");
        return 0u;
    }

    g_afp_type = AFP_TYPE_WAV;
    g_afp_src_channels = fmt_channels;
    g_afp_src_bits = fmt_bits;
    g_afp_flags = 0u;
    if(fmt_bits == 16u) g_afp_flags |= AFP_FLAG_WAV_16BIT;
    if(fmt_channels == 2u) g_afp_flags |= AFP_FLAG_WAV_STEREO;
    g_afp_data_pos = 0ul;
    g_afp_stream_file_pos = g_afp_data_offset;
    g_afp_stream_off = 0u;
    g_afp_stream_len = 0u;
    g_afp_stream_eof = 0u;
    AFP_SetRate(fmt_hz);
    return 1u;
}

static unsigned int AFP_LoadPCMFromWAV(void)
{
    unsigned int bytes_per_frame;
    unsigned int avail;
    unsigned int frames;
    unsigned int i;
    unsigned char *src;
    signed short left;
    signed short right;

    bytes_per_frame = (unsigned int)((((g_afp_flags & AFP_FLAG_WAV_16BIT) != 0u) ? 2u : 1u) * (((g_afp_flags & AFP_FLAG_WAV_STEREO) != 0u) ? 2u : 1u));
    if(bytes_per_frame == 0u) return 0u;
    if(g_afp_data_pos >= g_afp_data_size) return 0u;

    if(AFP_StreamAvail() < bytes_per_frame)
    {
        if(AFP_StreamEnsure((unsigned int)(bytes_per_frame * 16u)) == 0u) return 0u;
    }

    avail = AFP_StreamAvail();
    avail /= bytes_per_frame;
    if(avail == 0u) return 0u;
    frames = avail;
    if(frames > g_afp_pcm_cap_frames) frames = g_afp_pcm_cap_frames;

    src = &g_afp_stream_buf[g_afp_stream_off];
    for(i = 0u; i < frames; i++)
    {
        if((g_afp_flags & AFP_FLAG_WAV_16BIT) != 0u)
        {
            left = (signed short)((signed short)src[0] | ((signed short)src[1] << 8));
            src += 2;
            if((g_afp_flags & AFP_FLAG_WAV_STEREO) != 0u)
            {
                right = (signed short)((signed short)src[0] | ((signed short)src[1] << 8));
                src += 2;
            }
            else
            {
                right = left;
            }
        }
        else
        {
            left = (signed short)(((int)src[0] - 128) << 8);
            src += 1;
            if((g_afp_flags & AFP_FLAG_WAV_STEREO) != 0u)
            {
                right = (signed short)(((int)src[0] - 128) << 8);
                src += 1;
            }
            else
            {
                right = left;
            }
        }
        g_afp_pcm[(i * 2u) + 0u] = left;
        g_afp_pcm[(i * 2u) + 1u] = right;
    }

    g_afp_stream_off = (unsigned int)(g_afp_stream_off + (frames * bytes_per_frame));
    g_afp_data_pos += (unsigned long)(frames * bytes_per_frame);
    if((g_afp_stream_off >= g_afp_stream_len) && (g_afp_stream_len != 0u))
    {
        g_afp_stream_off = 0u;
        g_afp_stream_len = 0u;
    }
    g_afp_pcm_frames = frames;
    return frames;
}

static unsigned int AFP_LoadPCMFromMP3(void)
{
    mp3dec_frame_info_t info;
    int samples;
    unsigned int avail;
    unsigned int i;
    unsigned int frames;
    unsigned int total_frames = 0u;
    signed short s;
    signed short *dst;

    for(;;)
    {
        if(total_frames >= (g_afp_pcm_cap_frames - AFP_PCM_FRAME_CHUNK))
        {
            break;
        }

        if(AFP_StreamEnsure(g_afp_mp3_stream_min) == 0u)
        {
            AFP_SetError("MP3 READ FAIL");
            return 0u;
        }

        avail = AFP_StreamAvail();
        if(avail == 0u) break;

        memset(&info,0,sizeof(info));
        dst = &g_afp_pcm[total_frames * 2u];
        samples = mp3dec_decode_frame(&g_afp_mp3d,&g_afp_stream_buf[g_afp_stream_off],(int)avail,dst,&info);

        if(info.frame_bytes > 0)
        {
            g_afp_stream_off = (unsigned int)(g_afp_stream_off + (unsigned int)info.frame_bytes);
            if(g_afp_stream_off >= g_afp_stream_len)
            {
                g_afp_stream_off = 0u;
                g_afp_stream_len = 0u;
            }
        }
        else if(g_afp_stream_eof == 0u)
        {
            if(AFP_StreamFillMore() == 0u)
            {
                AFP_SetError("MP3 READ FAIL");
                return 0u;
            }
            if((AFP_StreamAvail() == avail) && (avail >= g_afp_stream_cap))
            {
                AFP_StreamCompact();
                if((AFP_StreamAvail() == avail) && (avail >= g_afp_stream_cap))
                {
                    g_afp_stream_off++;
                }
            }
            if(total_frames >= AFP_PCM_FRAME_CHUNK)
            {
                break;
            }
            continue;
        }
        else
        {
            break;
        }

        if(samples > 0)
        {
            if((info.channels != 1) && (info.channels != 2))
            {
                AFP_SetError("MP3 CH BAD");
                return 0u;
            }
            if((info.hz < 8000) || (info.hz > 48000))
            {
                AFP_SetError("MP3 RATE BAD");
                return 0u;
            }

            g_afp_type = AFP_TYPE_MP3;
            g_afp_src_channels = (unsigned int)info.channels;
            g_afp_src_bits = 16u;
            AFP_SetRate((unsigned int)info.hz);
            frames = (unsigned int)samples;
            if((total_frames + frames) > g_afp_pcm_cap_frames)
            {
                frames = g_afp_pcm_cap_frames - total_frames;
            }
            if(info.channels == 1)
            {
                for(i = frames; i > 0u; i--)
                {
                    s = dst[i - 1u];
                    dst[((i - 1u) * 2u) + 0u] = s;
                    dst[((i - 1u) * 2u) + 1u] = s;
                }
            }
            total_frames = (unsigned int)(total_frames + frames);
            if((AFP_StreamAvail() < g_afp_mp3_stream_min) && (g_afp_stream_eof == 0u))
            {
                if(AFP_StreamFillMore() == 0u)
                {
                    AFP_SetError("MP3 READ FAIL");
                    return 0u;
                }
            }
            continue;
        }

        if((g_afp_stream_eof != 0u) && (AFP_StreamAvail() == 0u)) break;
    }

    g_afp_pcm_frames = total_frames;
    return total_frames;
}

static unsigned int AFP_LoadNextPCM(void)
{
    g_afp_pcm_phase_q16 = 0ul;
    g_afp_pcm_frames = 0u;
    if(g_afp_type == AFP_TYPE_WAV) return AFP_LoadPCMFromWAV();
    if(g_afp_type == AFP_TYPE_MP3) return AFP_LoadPCMFromMP3();
    return 0u;
}

static void AFP_RenderToRing(void)
{
    unsigned int level;
    unsigned int produced;
    unsigned long phase_limit;
    unsigned int idx;
    signed short left;
    signed short right;

    if(g_afp_state != AFP_STATE_PLAYING) return;

    level = MOD_AudioRingLevel();
    produced = 0u;
    while((level < MOD_AUDIO_FILL_TARGET) && (produced < MOD_AUDIO_FILL_BURST))
    {
        while((g_afp_pcm_frames == 0u) || (g_afp_pcm_phase_q16 >= ((unsigned long)g_afp_pcm_frames << 16)))
        {
            if(g_afp_pcm_frames != 0u)
            {
                phase_limit = ((unsigned long)g_afp_pcm_frames << 16);
                if(g_afp_pcm_phase_q16 >= phase_limit) g_afp_pcm_phase_q16 -= phase_limit;
            }
            if(AFP_LoadNextPCM() == 0u)
            {
                g_afp_finished = 1u;
                return;
            }
        }

        idx = (unsigned int)(g_afp_pcm_phase_q16 >> 16);
        if(idx >= g_afp_pcm_frames)
        {
            g_afp_pcm_phase_q16 = ((unsigned long)g_afp_pcm_frames << 16);
            continue;
        }

        left = g_afp_pcm[(idx * 2u) + 0u];
        right = g_afp_pcm[(idx * 2u) + 1u];
        if(MOD_AudioRingPush(left,right) == 0u) break;
        g_afp_pcm_phase_q16 += g_afp_step_q16;
        level++;
        produced++;

        g_afp_out_sample_accum += 100ul;
        if(g_afp_out_sample_accum >= MOD_OUTPUT_RATE)
        {
            g_afp_play_time_cs += (unsigned long)(g_afp_out_sample_accum / MOD_OUTPUT_RATE);
            g_afp_out_sample_accum %= MOD_OUTPUT_RATE;
        }
    }
}

static unsigned int AFP_HitButton(unsigned int x,unsigned int y)
{
    if((x >= AFP_RAND_X) && (x < (AFP_RAND_X + AFP_RAND_W)) && (y >= AFP_RAND_Y) && (y < (AFP_RAND_Y + AFP_RAND_H))) return 6u;
    if((y >= AFP_BTN_Y) && (y < (AFP_BTN_Y + AFP_BTN_H)))
    {
        if((x >= AFP_BTN_BACK_X) && (x < (AFP_BTN_BACK_X + AFP_BTN_W))) return 1u;
        if((x >= AFP_BTN_PREV_X) && (x < (AFP_BTN_PREV_X + AFP_BTN_W))) return 2u;
        if((x >= AFP_BTN_PLAY_X) && (x < (AFP_BTN_PLAY_X + AFP_BTN_W))) return 3u;
        if((x >= AFP_BTN_STOP_X) && (x < (AFP_BTN_STOP_X + AFP_BTN_W))) return 4u;
        if((x >= AFP_BTN_NEXT_X) && (x < (AFP_BTN_NEXT_X + AFP_BTN_W))) return 5u;
    }
    return 0u;
}

static void AFP_DrawStaticUI(void)
{
    UI_FillScreen(Black);
    UI_FillRect(0u,0u,UI_LCD_W,22u,Dark_Blue);
    UI_DrawHLine(0u,22u,UI_LCD_W,White);
    UI_Text((const unsigned char *)"AUDIO PLAYER",8u,4u,1u,Dark_Blue,White);
    MOD_Button(AFP_RAND_X,AFP_RAND_Y,AFP_RAND_W,AFP_RAND_H,(const unsigned char *)"RAND",g_afp_rand_mode);
    UI_Text((const unsigned char *)g_browser_entries[g_afp_selected_entry].name,8u,34u,1u,Black,White);
    UI_Text((const unsigned char *)"TYPE:",8u,64u,1u,Black,White);
    UI_Text((const unsigned char *)"STATE:",8u,86u,1u,Black,White);
    UI_Text((const unsigned char *)"RATE:",8u,108u,1u,Black,White);
    UI_Text((const unsigned char *)"CH/BIT:",8u,130u,1u,Black,White);
    UI_Text((const unsigned char *)"TIME:",8u,152u,1u,Black,White);
    MOD_Button(AFP_BTN_BACK_X,AFP_BTN_Y,AFP_BTN_W,AFP_BTN_H,(const unsigned char *)"BACK",0u);
    MOD_Button(AFP_BTN_PREV_X,AFP_BTN_Y,AFP_BTN_W,AFP_BTN_H,(const unsigned char *)"PREV",0u);
    MOD_Button(AFP_BTN_PLAY_X,AFP_BTN_Y,AFP_BTN_W,AFP_BTN_H,(const unsigned char *)"PLAY",0u);
    MOD_Button(AFP_BTN_STOP_X,AFP_BTN_Y,AFP_BTN_W,AFP_BTN_H,(const unsigned char *)"STOP",0u);
    MOD_Button(AFP_BTN_NEXT_X,AFP_BTN_Y,AFP_BTN_W,AFP_BTN_H,(const unsigned char *)"NEXT",0u);
    UI_DrawFooter((const unsigned char *)"WAV/MP3 player. BACK returns to browser");
    g_afp_last_ui_type = 0xFFFFu;
    g_afp_last_ui_state = 0xFFFFu;
    g_afp_last_ui_rate = 0xFFFFu;
    g_afp_last_ui_ch = 0xFFFFu;
    g_afp_last_ui_bits = 0xFFFFu;
    g_afp_last_ui_time_cs = 0xFFFFFFFFul;
}

static unsigned int AFP_IsUIDirty(void)
{
    if(g_afp_last_ui_type != g_afp_type) return 1u;
    if(g_afp_last_ui_state != g_afp_state) return 1u;
    if(g_afp_last_ui_rate != g_afp_src_hz) return 1u;
    if(g_afp_last_ui_ch != g_afp_src_channels) return 1u;
    if(g_afp_last_ui_bits != g_afp_src_bits) return 1u;
    if((g_afp_last_ui_time_cs / 100ul) != (g_afp_play_time_cs / 100ul)) return 1u;
    return 0u;
}

static unsigned int AFP_GetUIRefreshTicks(void)
{
    if(g_afp_state == AFP_STATE_PLAYING)
    {
        if(g_afp_type == AFP_TYPE_MP3) return AFP_MP3_UI_REFRESH_PLAY_TICKS;
        return AFP_UI_REFRESH_PLAY_TICKS;
    }
    if(g_afp_type == AFP_TYPE_MP3) return AFP_MP3_UI_REFRESH_IDLE_TICKS;
    return AFP_UI_REFRESH_IDLE_TICKS;
}

static unsigned int AFP_GetTouchTicks(void)
{
    if(g_afp_type == AFP_TYPE_MP3)
    {
        if(g_afp_state == AFP_STATE_PLAYING) return AFP_MP3_TOUCH_PLAY_TICKS;
        return AFP_MP3_TOUCH_IDLE_TICKS;
    }
    return 0u;
}

static void AFP_DrawDynamicUI(void)
{
    char buf[16];
    unsigned int sec;
    unsigned int min;

    if(g_afp_last_ui_type != g_afp_type)
    {
        UI_FillRect(70u,64u,140u,16u,Black);
        if(g_afp_type == AFP_TYPE_WAV) UI_Text((const unsigned char *)"WAV",70u,64u,1u,Black,White);
        else if(g_afp_type == AFP_TYPE_MP3) UI_Text((const unsigned char *)"MP3",70u,64u,1u,Black,White);
        else UI_Text((const unsigned char *)"UNKNOWN",70u,64u,1u,Black,White);
        g_afp_last_ui_type = g_afp_type;
    }

    if(g_afp_last_ui_state != g_afp_state)
    {
        UI_FillRect(70u,86u,140u,16u,Black);
        if(g_afp_state == AFP_STATE_PLAYING) UI_Text((const unsigned char *)"PLAYING",70u,86u,1u,Black,White);
        else if(g_afp_state == AFP_STATE_PAUSED) UI_Text((const unsigned char *)"PAUSED",70u,86u,1u,Black,White);
        else if(g_afp_state == AFP_STATE_STOPPED) UI_Text((const unsigned char *)"STOPPED",70u,86u,1u,Black,White);
        else UI_Text((const unsigned char *)"ERROR",70u,86u,1u,Black,White);
        MOD_Button(AFP_BTN_PLAY_X,AFP_BTN_Y,AFP_BTN_W,AFP_BTN_H,(g_afp_state == AFP_STATE_PLAYING) ? (const unsigned char *)"PAUSE" : (const unsigned char *)"PLAY",0u);
        g_afp_last_ui_state = g_afp_state;
    }

    if(g_afp_last_ui_rate != g_afp_src_hz)
    {
        UI_FillRect(70u,108u,120u,16u,Black);
        tostring3((unsigned long)g_afp_src_hz,buf);
        UI_Text((const unsigned char *)buf,70u,108u,1u,Black,White);
        g_afp_last_ui_rate = g_afp_src_hz;
    }

    if((g_afp_last_ui_ch != g_afp_src_channels) || (g_afp_last_ui_bits != g_afp_src_bits))
    {
        UI_FillRect(70u,130u,140u,16u,Black);
        tostring3((unsigned long)g_afp_src_channels,buf);
        UI_Text((const unsigned char *)buf,70u,130u,1u,Black,White);
        UI_Text((const unsigned char *)"/",82u,130u,1u,Black,White);
        tostring3((unsigned long)g_afp_src_bits,buf);
        UI_Text((const unsigned char *)buf,92u,130u,1u,Black,White);
        g_afp_last_ui_ch = g_afp_src_channels;
        g_afp_last_ui_bits = g_afp_src_bits;
    }

    if((g_afp_last_ui_time_cs / 100ul) != (g_afp_play_time_cs / 100ul))
    {
        UI_FillRect(70u,152u,140u,16u,Black);
        min = (unsigned int)(g_afp_play_time_cs / 6000ul);
        sec = (unsigned int)((g_afp_play_time_cs / 100ul) % 60ul);
        tostring3((unsigned long)min,buf);
        UI_Text((const unsigned char *)buf,70u,152u,1u,Black,White);
        UI_Text((const unsigned char *)":",82u,152u,1u,Black,White);
        if(sec < 10u) UI_Text((const unsigned char *)"0",92u,152u,1u,Black,White);
        tostring3((unsigned long)sec,buf);
        UI_Text((const unsigned char *)buf,(sec < 10u) ? 102u : 92u,152u,1u,Black,White);
        g_afp_last_ui_time_cs = (g_afp_play_time_cs / 100ul) * 100ul;
    }
}

static void AFP_ShowErrorAndWait(void)
{
    UI_FillScreen(Black);
    UI_DrawCenteredMessage((const unsigned char *)"AUDIO PLAYER ERROR",84u,Black,White);
    UI_DrawCenteredMessage((const unsigned char *)g_afp_error_text,112u,Black,White);
    UI_DrawFooter((const unsigned char *)"Tap to return");
    while(1)
    {
        USBH_Service();
        if(Touch_ReadPoint(&g_afp_touch_last_x,&g_afp_touch_last_y) != 0u)
        {
            while(Touch_ReadPoint(&g_afp_touch_last_x,&g_afp_touch_last_y) != 0u)
            {
                USBH_Service();
            }
            break;
        }
    }
}

static unsigned char AFP_OpenEntry(unsigned int entry)
{
    unsigned char type;

    AFP_ResetState();
    g_afp_selected_entry = entry;
    type = FS_Get_Entry_Type(entry);
    if(AFP_IsAudioType(type) == 0u)
    {
        AFP_SetError("NOT AUDIO");
        return 0u;
    }

    if(AFP_AllocBuffers() == 0u)
    {
        return 0u;
    }

    if(FS_Open_File_By_Index(entry) == 0u)
    {
        AFP_SetError("OPEN FAIL");
        return 0u;
    }

    if(type == VFS_TYPE_WAV)
    {
        if(AFP_ParseWAV() == 0u) return 0u;
    }
    else
    {
        g_afp_type = AFP_TYPE_MP3;
        g_afp_src_bits = 16u;
        g_afp_stream_file_pos = 0ul;
        g_afp_stream_off = 0u;
        g_afp_stream_len = 0u;
        g_afp_stream_eof = 0u;
        mp3dec_init(&g_afp_mp3d);
        if(AFP_StreamEnsure(g_afp_mp3_stream_min) == 0u)
        {
            AFP_SetError("MP3 READ FAIL");
            return 0u;
        }
    }

    MOD_AudioStop();
    MOD_AudioRingReset();
    g_afp_pcm_frames = 0u;
    g_afp_pcm_phase_q16 = 0ul;
    g_afp_state = AFP_STATE_PLAYING;
    g_afp_finished = 0u;
    AFP_DrawStaticUI();
    AFP_DrawDynamicUI();
    while((MOD_AudioRingLevel() < MOD_AUDIO_FILL_TARGET) && (g_afp_finished == 0u) && (g_afp_state == AFP_STATE_PLAYING))
    {
        if(MOD_AudioRingLevel() < MOD_AUDIO_FILL_TARGET) AFP_RenderToRing();
        if((g_afp_type == AFP_TYPE_MP3) && (MOD_AudioRingLevel() < AFP_MP3_SAFE_LEVEL))
        {
            AFP_RenderToRing();
            AFP_RenderToRing();
        }
    }
    MOD_AudioStart();
    return 1u;
}

static void AFP_StopPlayback(void)
{
    MOD_AudioStop();
    MOD_AudioRingReset();
    g_afp_state = AFP_STATE_STOPPED;
    g_afp_finished = 0u;
    g_afp_pcm_frames = 0u;
    g_afp_pcm_phase_q16 = 0ul;
    g_afp_play_time_cs = 0ul;
    g_afp_out_sample_accum = 0ul;
}

static void AFP_DoButton(unsigned int btn,unsigned char *done)
{
    unsigned int entry;

    if(btn == 1u)
    {
        *done = 1u;
    }
    else if(btn == 2u)
    {
        entry = AFP_FindAdjacentEntry(g_afp_selected_entry,-1);
        if(entry != 0u)
        {
            if(AFP_OpenEntry(entry) == 0u)
            {
                AFP_ShowErrorAndWait();
                *done = 1u;
            }
        }
    }
    else if(btn == 3u)
    {
        if(g_afp_state == AFP_STATE_PLAYING) g_afp_state = AFP_STATE_PAUSED;
        else if(g_afp_state == AFP_STATE_PAUSED) g_afp_state = AFP_STATE_PLAYING;
        else if(g_afp_state == AFP_STATE_STOPPED)
        {
            if(AFP_OpenEntry(g_afp_selected_entry) == 0u)
            {
                AFP_ShowErrorAndWait();
                *done = 1u;
            }
        }
    }
    else if(btn == 4u)
    {
        AFP_StopPlayback();
    }
    else if(btn == 5u)
    {
        if(g_afp_rand_mode != 0u) entry = AFP_FindRandomEntry(g_afp_selected_entry);
        else entry = AFP_FindAdjacentEntry(g_afp_selected_entry,1);
        if(entry != 0u)
        {
            if(AFP_OpenEntry(entry) == 0u)
            {
                AFP_ShowErrorAndWait();
                *done = 1u;
            }
        }
    }
    else if(btn == 6u)
    {
        g_afp_rand_mode ^= 1u;
        MOD_Button(AFP_RAND_X,AFP_RAND_Y,AFP_RAND_W,AFP_RAND_H,(const unsigned char *)"RAND",g_afp_rand_mode);
    }
}

static void AFP_TaskTouch(unsigned char *done)
{
    unsigned int tx;
    unsigned int ty;
    unsigned int btn;

    if(Touch_ReadPoint(&tx,&ty) != 0u)
    {
        g_afp_touch_last = 1u;
        g_afp_touch_last_x = tx;
        g_afp_touch_last_y = ty;
        g_afp_btn_down_now = AFP_HitButton(tx,ty);
        if((g_afp_btn_down == 0u) && (g_afp_btn_down_now != 0u))
        {
            g_afp_btn_down = g_afp_btn_down_now;
            btn = g_afp_btn_down;
            if(btn == 1u) MOD_Button(AFP_BTN_BACK_X,AFP_BTN_Y,AFP_BTN_W,AFP_BTN_H,(const unsigned char *)"BACK",1u);
            else if(btn == 2u) MOD_Button(AFP_BTN_PREV_X,AFP_BTN_Y,AFP_BTN_W,AFP_BTN_H,(const unsigned char *)"PREV",1u);
            else if(btn == 3u) MOD_Button(AFP_BTN_PLAY_X,AFP_BTN_Y,AFP_BTN_W,AFP_BTN_H,(g_afp_state == AFP_STATE_PLAYING) ? (const unsigned char *)"PAUSE" : (const unsigned char *)"PLAY",1u);
            else if(btn == 4u) MOD_Button(AFP_BTN_STOP_X,AFP_BTN_Y,AFP_BTN_W,AFP_BTN_H,(const unsigned char *)"STOP",1u);
            else if(btn == 5u) MOD_Button(AFP_BTN_NEXT_X,AFP_BTN_Y,AFP_BTN_W,AFP_BTN_H,(const unsigned char *)"NEXT",1u);
            else if(btn == 6u) MOD_Button(AFP_RAND_X,AFP_RAND_Y,AFP_RAND_W,AFP_RAND_H,(const unsigned char *)"RAND",1u);
        }
        return;
    }

    if(g_afp_touch_last != 0u)
    {
        btn = AFP_HitButton(g_afp_touch_last_x,g_afp_touch_last_y);
        if((btn != 0u) && (btn == g_afp_btn_down)) AFP_DoButton(btn,done);
        MOD_Button(AFP_BTN_BACK_X,AFP_BTN_Y,AFP_BTN_W,AFP_BTN_H,(const unsigned char *)"BACK",0u);
        MOD_Button(AFP_BTN_PREV_X,AFP_BTN_Y,AFP_BTN_W,AFP_BTN_H,(const unsigned char *)"PREV",0u);
        MOD_Button(AFP_BTN_PLAY_X,AFP_BTN_Y,AFP_BTN_W,AFP_BTN_H,(g_afp_state == AFP_STATE_PLAYING) ? (const unsigned char *)"PAUSE" : (const unsigned char *)"PLAY",0u);
        MOD_Button(AFP_BTN_STOP_X,AFP_BTN_Y,AFP_BTN_W,AFP_BTN_H,(const unsigned char *)"STOP",0u);
        MOD_Button(AFP_BTN_NEXT_X,AFP_BTN_Y,AFP_BTN_W,AFP_BTN_H,(const unsigned char *)"NEXT",0u);
        MOD_Button(AFP_RAND_X,AFP_RAND_Y,AFP_RAND_W,AFP_RAND_H,(const unsigned char *)"RAND",g_afp_rand_mode);
        g_afp_touch_last = 0u;
        g_afp_btn_down = 0u;
        g_afp_btn_down_now = 0u;
    }
}

static void AFP_PlayerScreen(unsigned int entry)
{
    unsigned char done;
    unsigned int now;
    unsigned int ui_next;
    unsigned int usb_next;
    unsigned int touch_next;
    unsigned int next_entry;
    unsigned int level;

    done = 0u;
    if(AFP_OpenEntry(entry) == 0u)
    {
        AFP_ShowErrorAndWait();
        print = 0u;
        return;
    }

    now = MOD_CoreTimerGet();
    ui_next = now + AFP_GetUIRefreshTicks();
    if(g_afp_type == AFP_TYPE_MP3)
    {
        usb_next = now + AFP_MP3_USB_SERVICE_TICKS;
        touch_next = now + AFP_GetTouchTicks();
    }
    else
    {
        usb_next = now + AFP_USB_SERVICE_TICKS;
        touch_next = now;
    }

    while(done == 0u)
    {
        if((g_afp_type == AFP_TYPE_MP3) && (g_afp_state == AFP_STATE_PLAYING))
        {
            unsigned int render_budget = AFP_MP3_RENDER_BUDGET;
            do
            {
                AFP_RenderToRing();
                level = MOD_AudioRingLevel();
                now = MOD_CoreTimerGet();
                if(MOD_TimeReached(now,touch_next) != 0u)
                {
                    AFP_TaskTouch(&done);
                    touch_next = now + AFP_GetTouchTicks();
                    if(done != 0u) break;
                }
                if(MOD_TimeReached(now,usb_next) != 0u)
                {
                    USBH_Service();
                    if(USBH_IsReady() == 0u)
                    {
                        AFP_SetError("USB DISCONNECTED");
                        done = 1u;
                        break;
                    }
                    usb_next = now + AFP_MP3_USB_SERVICE_TICKS;
                }
                if(render_budget != 0u) render_budget--;
            } while((level < AFP_MP3_SAFE_LEVEL) && (g_afp_finished == 0u) && (g_afp_state == AFP_STATE_PLAYING) && (render_budget != 0u));
        }
        else
        {
            AFP_RenderToRing();
        }

        now = MOD_CoreTimerGet();
        if(MOD_TimeReached(now,touch_next) != 0u)
        {
            AFP_TaskTouch(&done);
            if(g_afp_type == AFP_TYPE_MP3) touch_next = now + AFP_GetTouchTicks();
            else touch_next = now;
        }

        if(MOD_AudioRingLevel() < MOD_AUDIO_FILL_TARGET)
        {
            AFP_RenderToRing();
        }

        if((done == 0u) && (g_afp_finished != 0u) && (g_afp_state == AFP_STATE_PLAYING))
        {
            next_entry = AFP_FindAutoNextEntry(g_afp_selected_entry);
            if((next_entry != 0u) && (next_entry != g_afp_selected_entry))
            {
                if(AFP_OpenEntry(next_entry) == 0u)
                {
                    AFP_ShowErrorAndWait();
                    done = 1u;
                }
                now = MOD_CoreTimerGet();
                if(g_afp_type == AFP_TYPE_MP3)
                {
                    ui_next = now + AFP_GetUIRefreshTicks();
                    usb_next = now + AFP_MP3_USB_SERVICE_TICKS;
                    touch_next = now + AFP_GetTouchTicks();
                }
                else
                {
                    ui_next = now + AFP_GetUIRefreshTicks();
                    usb_next = now + AFP_USB_SERVICE_TICKS;
                    touch_next = now;
                }
                continue;
            }
            else
            {
                AFP_StopPlayback();
            }
        }

        now = MOD_CoreTimerGet();
        if(MOD_TimeReached(now,usb_next) != 0u)
        {
            USBH_Service();
            if(USBH_IsReady() == 0u)
            {
                AFP_SetError("USB DISCONNECTED");
                break;
            }
            if(g_afp_type == AFP_TYPE_MP3) usb_next = now + AFP_MP3_USB_SERVICE_TICKS;
            else usb_next = now + AFP_USB_SERVICE_TICKS;
        }

        if(MOD_TimeReached(now,ui_next) != 0u)
        {
            if(AFP_IsUIDirty() != 0u)
            {
                AFP_DrawDynamicUI();
            }
            ui_next = now + AFP_GetUIRefreshTicks();
        }
    }

    MOD_AudioStop();
    AFP_FreeBuffers();
    while(Touch_ReadPoint(&g_afp_touch_last_x,&g_afp_touch_last_y) != 0u)
    {
        USBH_Service();
    }
    print = 0u;
}

#endif
