#ifndef FS_GENERIC_H
#define FS_GENERIC_H

#include <string.h>

#define FS_TYPE_NONE   0u
#define FS_TYPE_FAT32  1u
#define FS_TYPE_EXFAT  2u
#define FS_TYPE_NTFS   3u

#define VFS_TYPE_DIR   1u
#define VFS_TYPE_AVI   2u
#define VFS_TYPE_FILE  3u
#define VFS_TYPE_JPEG  4u
#define VFS_TYPE_BMP   5u
#define VFS_TYPE_MOD   6u
#define VFS_TYPE_WAV   7u
#define VFS_TYPE_MP3   8u

#define VFS_MAX_ENTRIES         900u
#define VFS_NAME_LEN            80u
#define NTFS_MAX_RECORD_SIZE  4096u
#define NTFS_MAX_RUNS           64u
#define FILE_RESIDENT_MAX     2048u

unsigned char Filename_Table[50];

static unsigned char g_fs_type=FS_TYPE_NONE;
static unsigned long g_fs_part_start=0ul;
static unsigned int g_fs_bytes_per_sector=512u;
static unsigned long g_fs_sectors_per_cluster=1ul;
static unsigned long g_fs_cluster_size_bytes=512ul;

static unsigned long g_fat32_reserved_sectors=0ul;
static unsigned long g_fat32_sectors_per_fat=0ul;
static unsigned long g_fat32_fat_start=0ul;
static unsigned long g_fat32_data_start=0ul;
static unsigned long g_fat32_root_cluster=2ul;
static unsigned char g_fat32_num_fats=0u;

static unsigned long g_exfat_fat_start=0ul;
static unsigned long g_exfat_fat_length=0ul;
static unsigned long g_exfat_cluster_heap_start=0ul;
static unsigned long g_exfat_cluster_count=0ul;
static unsigned long g_exfat_root_cluster=2ul;
static unsigned char g_exfat_num_fats=0u;

static unsigned long long g_ntfs_total_sectors=0ull;
static unsigned long long g_ntfs_mft_lcn=0ull;
static unsigned int g_ntfs_record_size=1024u;
static unsigned int g_ntfs_index_block_size=4096u;
static unsigned char g_ntfs_record_buf[NTFS_MAX_RECORD_SIZE];
static unsigned char g_ntfs_index_buf[NTFS_MAX_RECORD_SIZE];

static unsigned long long g_current_dir_id=0ull;

typedef struct
{
    char name[VFS_NAME_LEN];
    unsigned char type;
    unsigned char flags;
    unsigned long size;
    unsigned long long object_id;
} FS_BROWSER_ENTRY;

static FS_BROWSER_ENTRY g_browser_entries[VFS_MAX_ENTRIES+1u];
static unsigned int g_browser_entry_count=0u;

typedef struct
{
    unsigned long long lcn;
    unsigned long long len;
} FS_NTFS_RUN;

typedef struct
{
    unsigned char valid;
    unsigned char fs_type;
    unsigned char flags;
    unsigned char resident;
    unsigned long size;
    unsigned long start_cluster;
    unsigned long cached_cluster;
    unsigned long cached_cluster_index;
    unsigned char cluster_cache_valid;
    unsigned long cached_sector_number;
    unsigned char sector_cache_valid;
    unsigned char sector_buffer[512];
    unsigned int resident_size;
    unsigned char resident_buffer[FILE_RESIDENT_MAX];
    unsigned char run_count;
    FS_NTFS_RUN runs[NTFS_MAX_RUNS];
} FS_FILE_HANDLE;

static FS_FILE_HANDLE g_current_file;

static unsigned long FS_ReadLE32(const unsigned char *p)
{
    unsigned long v;
    v=(unsigned long)p[0];
    v|=((unsigned long)p[1] << 8);
    v|=((unsigned long)p[2] << 16);
    v|=((unsigned long)p[3] << 24);
    return v;
}

static unsigned int FS_ReadLE16(const unsigned char *p)
{
    unsigned int v;
    v=(unsigned int)p[0];
    v|=((unsigned int)p[1] << 8);
    return v;
}

static unsigned long long FS_ReadLE64(const unsigned char *p)
{
    unsigned long long v;
    v=(unsigned long long)p[0];
    v|=((unsigned long long)p[1] << 8);
    v|=((unsigned long long)p[2] << 16);
    v|=((unsigned long long)p[3] << 24);
    v|=((unsigned long long)p[4] << 32);
    v|=((unsigned long long)p[5] << 40);
    v|=((unsigned long long)p[6] << 48);
    v|=((unsigned long long)p[7] << 56);
    return v;
}

static signed long long FS_ReadSignedLE(const unsigned char *p,unsigned int count)
{
    signed long long v;
    unsigned int i;
    unsigned long long u;

    u=0ull;
    for(i=0u;i<count;i++)
    {
        u|=((unsigned long long)p[i] << (i*8u));
    }

    if((count!=0u)&&((p[count-1u] & 0x80u)!=0u))
    {
        for(i=count;i<8u;i++)
        {
            u|=((unsigned long long)0xFFu << (i*8u));
        }
    }

    v=(signed long long)u;
    return v;
}

static unsigned char FS_UpperAscii(unsigned char c)
{
    if((c>='a')&&(c<='z'))
    {
        c=(unsigned char)(c-0x20u);
    }
    return c;
}

static void FS_ClearString(char *s,unsigned int size)
{
    unsigned int i;
    for(i=0u;i<size;i++)
    {
        s[i]=0;
    }
}

static void FS_CopyName(char *dst,const char *src)
{
    unsigned int i;
    unsigned int len;
    unsigned int keep_head;
    unsigned int keep_tail;

    len=0u;
    while((len<259u)&&(src[len]!=0))
    {
        len++;
    }

    if(len<(VFS_NAME_LEN-1u))
    {
        for(i=0u;i<len;i++)
        {
            dst[i]=src[i];
        }
        dst[len]=0;
        return;
    }

    if((VFS_NAME_LEN-1u)<=12u)
    {
        for(i=0u;i<(VFS_NAME_LEN-1u);i++)
        {
            dst[i]=src[i];
        }
        dst[VFS_NAME_LEN-1u]=0;
        return;
    }

    keep_tail=8u;
    keep_head=(VFS_NAME_LEN-1u) - keep_tail - 1u;

    for(i=0u;i<keep_head;i++)
    {
        dst[i]=src[i];
    }

    dst[keep_head]='~';

    for(i=0u;i<keep_tail;i++)
    {
        dst[keep_head+1u+i]=src[len-keep_tail+i];
    }

    dst[VFS_NAME_LEN-1u]=0;
}

static void FS_TrimTrailingName(char *name)
{
    unsigned int len;

    len=0u;
    while((len<259u)&&(name[len]!=0))
    {
        len++;
    }

    while(len>0u)
    {
        if((name[len-1u]==' ')||(name[len-1u]=='.'))
        {
            name[len-1u]=0;
            len--;
        }
        else
        {
            break;
        }
    }
}

static unsigned char FS_NameIsAVI(const char *name)
{
    unsigned int len;
    unsigned int i;

    len=0u;
    for(i=0u;i<(VFS_NAME_LEN-1u);i++)
    {
        if(name[i]==0)
        {
            len=i;
            break;
        }
    }

    if(len<4u)
    {
        return 0u;
    }

    if((FS_UpperAscii((unsigned char)name[len-3u])=='A')&&
       (FS_UpperAscii((unsigned char)name[len-2u])=='V')&&
       (FS_UpperAscii((unsigned char)name[len-1u])=='I'))
    {
        if(name[len-4u]=='.')
        {
            return 1u;
        }
    }

    return 0u;
}

static unsigned char FS_NameEndsWithExt(const char *name,const char *ext)
{
    unsigned int name_len;
    unsigned int ext_len;
    unsigned int i;

    if((name==0)||(ext==0))
    {
        return 0u;
    }

    name_len=0u;
    while((name_len<(VFS_NAME_LEN-1u))&&(name[name_len]!=0))
    {
        name_len++;
    }

    ext_len=0u;
    while((ext_len<8u)&&(ext[ext_len]!=0))
    {
        ext_len++;
    }

    if((name_len<=ext_len)||(name[name_len-ext_len-1u]!='.'))
    {
        return 0u;
    }

    for(i=0u;i<ext_len;i++)
    {
        if(FS_UpperAscii((unsigned char)name[name_len-ext_len+i])!=FS_UpperAscii((unsigned char)ext[i]))
        {
            return 0u;
        }
    }

    return 1u;
}

static unsigned char FS_NameIsJPEG(const char *name)
{
    if(FS_NameEndsWithExt(name,"JPG")!=0u)
    {
        return 1u;
    }

    if(FS_NameEndsWithExt(name,"JPEG")!=0u)
    {
        return 1u;
    }

    return 0u;
}

static unsigned char FS_NameIsBMP(const char *name)
{
    if(FS_NameEndsWithExt(name,"BMP")!=0u)
    {
        return 1u;
    }

    return 0u;
}




static unsigned char FS_NameIsWAV(const char *name)
{
    if(FS_NameEndsWithExt(name,"WAV")!=0u) return 1u;
    if(FS_NameEndsWithExt(name,"WAVE")!=0u) return 1u;
    return 0u;
}

static unsigned char FS_NameIsMP3(const char *name)
{
    if(FS_NameEndsWithExt(name,"MP3")!=0u) return 1u;
    return 0u;
}

static unsigned char FS_NameIsMOD(const char *name)
{
    if(FS_NameEndsWithExt(name,"MOD")!=0u)
    {
        return 1u;
    }
    if(FS_NameEndsWithExt(name,"S3M")!=0u)
    {
        return 1u;
    }
    if(FS_NameEndsWithExt(name,"XM")!=0u)
    {
        return 1u;
    }

    return 0u;
}

static unsigned char FS_DetectFileTypeByName(const char *name)
{
    if(FS_NameIsAVI(name)!=0u)
    {
        return VFS_TYPE_AVI;
    }

    if(FS_NameIsJPEG(name)!=0u)
    {
        return VFS_TYPE_JPEG;
    }

    if(FS_NameIsBMP(name)!=0u)
    {
        return VFS_TYPE_BMP;
    }

    if(FS_NameIsMOD(name)!=0u)
    {
        return VFS_TYPE_MOD;
    }

    if(FS_NameIsWAV(name)!=0u)
    {
        return VFS_TYPE_WAV;
    }

    if(FS_NameIsMP3(name)!=0u)
    {
        return VFS_TYPE_MP3;
    }

    return VFS_TYPE_FILE;
}

static void FS_Debug_Text(const char *txt,unsigned int y)
{
    text3((unsigned char*)txt,0u,y,1u,Black,White);
}

static void FS_Debug_UL(const char *txt,unsigned long value,unsigned int y)
{
    FS_Debug_Text(txt,y);
    tostring3(value,buff2);
    text3(buff2,180u,y,1u,Black,White);
}

static unsigned char FS_IsEOC_FAT32(unsigned long cluster)
{
    if(cluster>=0x0FFFFFF8ul)
    {
        return 1u;
    }
    return 0u;
}

static unsigned char FS_IsEOC_EXFAT(unsigned long cluster)
{
    if(cluster>=0xFFFFFFF8ul)
    {
        return 1u;
    }
    return 0u;
}

static void FS_Reset_File_Handle(void)
{
    g_current_file.valid=0u;
    g_current_file.fs_type=FS_TYPE_NONE;
    g_current_file.flags=0u;
    g_current_file.resident=0u;
    g_current_file.size=0ul;
    g_current_file.start_cluster=0ul;
    g_current_file.cached_cluster=0ul;
    g_current_file.cached_cluster_index=0ul;
    g_current_file.cluster_cache_valid=0u;
    g_current_file.cached_sector_number=0ul;
    g_current_file.sector_cache_valid=0u;
    g_current_file.resident_size=0u;
    g_current_file.run_count=0u;
}

static void FS_Clear_Entries(void)
{
    unsigned int i;
    g_browser_entry_count=0u;
    for(i=0u;i<=VFS_MAX_ENTRIES;i++)
    {
        g_browser_entries[i].name[0]=0;
        g_browser_entries[i].type=0u;
        g_browser_entries[i].flags=0u;
        g_browser_entries[i].size=0ul;
        g_browser_entries[i].object_id=0ull;
    }
}

static unsigned char FS_NameVisibleForBrowser(const char *name)
{
    unsigned int i;
    unsigned char c;

    if(name==0)
    {
        return 0u;
    }

    if((name[0]==0)||(name[0]=='$'))
    {
        return 0u;
    }

    if((name[0]=='.')&&((name[1]==0)||((name[1]=='.')&&(name[2]==0))))
    {
        return 0u;
    }

    for(i=0u;i<(VFS_NAME_LEN-1u);i++)
    {
        c=(unsigned char)name[i];
        if(c==0u)
        {
            break;
        }
        if(c<0x20u)
        {
            return 0u;
        }
    }

    return 1u;
}

static unsigned char FS_Add_Entry(const char *name,unsigned char type,unsigned long size,unsigned long long object_id,unsigned char flags)
{
    if(FS_NameVisibleForBrowser(name)==0u)
    {
        return 0u;
    }

    if(g_browser_entry_count>=VFS_MAX_ENTRIES)
    {
        return 0u;
    }

    g_browser_entry_count++;
    FS_CopyName(g_browser_entries[g_browser_entry_count].name,name);

    if(type!=VFS_TYPE_DIR)
    {
        type=FS_DetectFileTypeByName(name);
    }

    g_browser_entries[g_browser_entry_count].type=type;
    g_browser_entries[g_browser_entry_count].size=size;
    g_browser_entries[g_browser_entry_count].object_id=object_id;
    g_browser_entries[g_browser_entry_count].flags=flags;
    return 1u;
}

static unsigned char FS_ReadBootSector(unsigned long sector)
{
    Read_Buffer(sector,buffer);
    if((buffer[510]!=0x55u)||(buffer[511]!=0xAAu))
    {
        return 0u;
    }
    return 1u;
}

static unsigned char FS_DetectBootAtSector(unsigned long sector)
{
    if(FS_ReadBootSector(sector)==0u)
    {
        return 0u;
    }

    if((buffer[3]=='E')&&(buffer[4]=='X')&&(buffer[5]=='F')&&(buffer[6]=='A')&&(buffer[7]=='T'))
    {
        g_fs_part_start=sector;
        g_fs_type=FS_TYPE_EXFAT;
        return 1u;
    }

    if((buffer[82]=='F')&&(buffer[83]=='A')&&(buffer[84]=='T')&&(buffer[85]=='3')&&(buffer[86]=='2'))
    {
        g_fs_part_start=sector;
        g_fs_type=FS_TYPE_FAT32;
        return 1u;
    }

    if((buffer[3]=='N')&&(buffer[4]=='T')&&(buffer[5]=='F')&&(buffer[6]=='S'))
    {
        g_fs_part_start=sector;
        g_fs_type=FS_TYPE_NTFS;
        return 1u;
    }

    return 0u;
}

static unsigned char FS_Detect_FileSystem(void)
{
    unsigned int i;
    unsigned long lba;
    unsigned char type;

    g_fs_type=FS_TYPE_NONE;
    g_fs_part_start=0ul;

    if(FS_DetectBootAtSector(0ul)!=0u)
    {
        return 1u;
    }

    if(FS_ReadBootSector(0ul)==0u)
    {
        return 0u;
    }

    for(i=0u;i<4u;i++)
    {
        type=buffer[0x1BEu + (i*16u) + 4u];
        lba=FS_ReadLE32(&buffer[0x1BEu + (i*16u) + 8u]);
        if((type!=0u)&&(lba!=0ul))
        {
            if(FS_DetectBootAtSector(lba)!=0u)
            {
                return 1u;
            }
        }
    }

    if(FS_DetectBootAtSector(8192ul)!=0u)
    {
        return 1u;
    }

    return 0u;
}

static unsigned long FS_FAT32_ClusterToSector(unsigned long cluster)
{
    return (g_fat32_data_start + ((cluster-2ul) * g_fs_sectors_per_cluster));
}

static unsigned long FS_FAT32_NextCluster(unsigned long cluster)
{
    unsigned long fat_offset;
    unsigned long fat_sector;
    unsigned int off;
    unsigned long next;

    fat_offset=cluster * 4ul;
    fat_sector=g_fat32_fat_start + (fat_offset / 512ul);
    off=(unsigned int)(fat_offset & 511ul);
    Read_Buffer(fat_sector,buffer);
    next=FS_ReadLE32(&buffer[off]) & 0x0FFFFFFFul;
    return next;
}

static void FS_FormatShort83(const unsigned char *entry,char *name)
{
    unsigned int i;
    unsigned int out;
    out=0u;
    FS_ClearString(name,VFS_NAME_LEN);
    for(i=0u;i<8u;i++)
    {
        if(entry[i]==0x20u)
        {
            break;
        }
        if(out<(VFS_NAME_LEN-1u))
        {
            name[out]=(char)entry[i];
            out++;
        }
    }

    if((entry[8]!=0x20u)||(entry[9]!=0x20u)||(entry[10]!=0x20u))
    {
        if(out<(VFS_NAME_LEN-1u))
        {
            name[out]='.';
            out++;
        }
        for(i=8u;i<11u;i++)
        {
            if(entry[i]==0x20u)
            {
                break;
            }
            if(out<(VFS_NAME_LEN-1u))
            {
                name[out]=(char)entry[i];
                out++;
            }
        }
    }
    name[out]=0;
}

static void FS_LFN_Append13(const unsigned char *entry,char *lfn)
{
    unsigned char ord;
    unsigned int base;
    unsigned int char_index;
    unsigned int pos;
    static const unsigned char char_offsets[13]={1u,3u,5u,7u,9u,14u,16u,18u,20u,22u,24u,28u,30u};
    unsigned int ch;

    ord=(unsigned char)(entry[0] & 0x1Fu);
    if(ord==0u)
    {
        return;
    }
    if((entry[0] & 0x40u)!=0u)
    {
        FS_ClearString(lfn,260u);
    }

    base=(unsigned int)(ord-1u) * 13u;

    for(char_index=0u;char_index<13u;char_index++)
    {
        pos=char_offsets[char_index];
        ch=FS_ReadLE16(&entry[pos]);
        if(ch==0x0000u)
        {
            if((base+char_index)<259u)
            {
                lfn[base+char_index]=0;
            }
            return;
        }
        if(ch==0xFFFFu)
        {
            return;
        }
        if((base+char_index)<259u)
        {
            if(ch<0x80u)
            {
                lfn[base+char_index]=(char)ch;
            }
            else
            {
                lfn[base+char_index]='_';
            }
        }
    }
}

static unsigned char FS_FAT32_Init(void)
{
    g_fs_bytes_per_sector=FS_ReadLE16(&buffer[0x0Bu]);
    g_fs_sectors_per_cluster=(unsigned long)buffer[0x0Du];
    g_fat32_reserved_sectors=(unsigned long)FS_ReadLE16(&buffer[0x0Eu]);
    g_fat32_num_fats=buffer[0x10u];
    g_fat32_sectors_per_fat=FS_ReadLE32(&buffer[0x24u]);
    g_fat32_root_cluster=FS_ReadLE32(&buffer[0x2Cu]);
    g_fat32_fat_start=g_fs_part_start + g_fat32_reserved_sectors;
    g_fat32_data_start=g_fs_part_start + g_fat32_reserved_sectors + ((unsigned long)g_fat32_num_fats * g_fat32_sectors_per_fat);
    g_fs_cluster_size_bytes=(unsigned long)g_fs_bytes_per_sector * g_fs_sectors_per_cluster;

    FS_Debug_Text("FAT32 Found",60u);
    FS_Debug_UL("Part start",g_fs_part_start,80u);
    FS_Debug_UL("Bytes/Sector",g_fs_bytes_per_sector,100u);
    FS_Debug_UL("Sec/Cluster",g_fs_sectors_per_cluster,120u);
    FS_Debug_UL("Root Cluster",g_fat32_root_cluster,140u);
    FS_Debug_UL("Data Start",g_fat32_data_start,160u);
    return 1u;
}

static unsigned int FS_FAT32_ListDirectory(unsigned long dir_cluster)
{
    unsigned long cluster;
    unsigned long sector;
    unsigned long next_cluster;
    unsigned long sector_index;
    unsigned int entry_offset;
    unsigned char attr;
    unsigned char first;
    unsigned char entry[32];
    char lfn[260];
    char name[VFS_NAME_LEN];
    unsigned long start_cluster;
    unsigned long size;
    unsigned char type;

    FS_Clear_Entries();
    FS_ClearString(lfn,260u);

    cluster=dir_cluster;
    if(cluster<2ul)
    {
        cluster=g_fat32_root_cluster;
    }

    while((cluster>=2ul)&&(FS_IsEOC_FAT32(cluster)==0u))
    {
        sector=FS_FAT32_ClusterToSector(cluster);
        for(sector_index=0ul;sector_index<g_fs_sectors_per_cluster;sector_index++)
        {
            Read_Buffer(sector+sector_index,buffer);
            for(entry_offset=0;entry_offset<512;entry_offset+=32)
            {
                memcpy(entry,&buffer[entry_offset],32u);
                first=entry[0];
                attr=entry[11];

                if(first==0x00u)
                {
                    return g_browser_entry_count;
                }
                if(first==0xE5u)
                {
                    FS_ClearString(lfn,260u);
                    continue;
                }
                if(attr==0x0Fu)
                {
                    FS_LFN_Append13(entry,lfn);
                    continue;
                }
                if((attr & 0x08u)!=0u)
                {
                    FS_ClearString(lfn,260u);
                    continue;
                }
                if(first=='.')
                {
                    FS_ClearString(lfn,260u);
                    continue;
                }

                if(lfn[0]!=0)
                {
                    FS_CopyName(name,lfn);
                }
                else
                {
                    FS_FormatShort83(entry,name);
                }

                start_cluster=((unsigned long)FS_ReadLE16(&entry[20]) << 16) | (unsigned long)FS_ReadLE16(&entry[26]);
                size=FS_ReadLE32(&entry[28]);
                if((attr & 0x10u)!=0u)
                {
                    type=VFS_TYPE_DIR;
                }
                else
                {
                    type=FS_DetectFileTypeByName(name);
                }

                FS_Add_Entry(name,type,size,(unsigned long long)start_cluster,0u);
                FS_ClearString(lfn,260u);
            }
        }
        next_cluster=FS_FAT32_NextCluster(cluster);
        if((next_cluster<2ul)||(FS_IsEOC_FAT32(next_cluster)!=0u))
        {
            break;
        }
        cluster=next_cluster;
    }

    return g_browser_entry_count;
}

static unsigned char FS_FAT32_OpenFile(unsigned long start_cluster,unsigned long size)
{
    FS_Reset_File_Handle();
    if(start_cluster<2ul)
    {
        return 0u;
    }
    g_current_file.valid=1u;
    g_current_file.fs_type=FS_TYPE_FAT32;
    g_current_file.size=size;
    g_current_file.start_cluster=start_cluster;
    return 1u;
}

static unsigned char FS_FAT32_MapPos(unsigned long pos,unsigned long *sector,unsigned int *offset)
{
    unsigned long cluster_index;
    unsigned long cluster;
    unsigned long i;
    unsigned long byte_in_cluster;
    unsigned long sector_in_cluster;

    cluster_index=pos / g_fs_cluster_size_bytes;
    byte_in_cluster=pos % g_fs_cluster_size_bytes;
    sector_in_cluster=byte_in_cluster / g_fs_bytes_per_sector;
    *offset=(unsigned int)(byte_in_cluster % g_fs_bytes_per_sector);

    if((g_current_file.cluster_cache_valid!=0u)&&(cluster_index>=g_current_file.cached_cluster_index))
    {
        cluster=g_current_file.cached_cluster;
        i=g_current_file.cached_cluster_index;
    }
    else
    {
        cluster=g_current_file.start_cluster;
        i=0ul;
    }

    while(i<cluster_index)
    {
        cluster=FS_FAT32_NextCluster(cluster);
        if((cluster<2ul)||(FS_IsEOC_FAT32(cluster)!=0u))
        {
            return 0u;
        }
        i++;
    }

    g_current_file.cached_cluster=cluster;
    g_current_file.cached_cluster_index=cluster_index;
    g_current_file.cluster_cache_valid=1u;
    *sector=FS_FAT32_ClusterToSector(cluster) + sector_in_cluster;
    return 1u;
}

static unsigned long FS_EXFAT_ClusterToSector(unsigned long cluster)
{
    return (g_exfat_cluster_heap_start + ((cluster-2ul) * g_fs_sectors_per_cluster));
}

static unsigned long FS_EXFAT_NextCluster(unsigned long cluster)
{
    unsigned long fat_sector;
    unsigned int fat_offset;
    unsigned long next;
    unsigned long fat_entry_offset;

    fat_entry_offset=cluster * 4ul;
    fat_sector=g_exfat_fat_start + (fat_entry_offset / 512ul);
    fat_offset=(unsigned int)(fat_entry_offset & 511ul);
    Read_Buffer(fat_sector,buffer);
    next=FS_ReadLE32(&buffer[fat_offset]);
    return next;
}

static unsigned char FS_EXFAT_Init(void)
{
    g_fs_bytes_per_sector=(unsigned int)(1u << buffer[0x6Cu]);
    g_fs_sectors_per_cluster=(unsigned long)(1ul << buffer[0x6Du]);
    g_exfat_num_fats=buffer[0x6Eu];
    g_exfat_fat_start=g_fs_part_start + FS_ReadLE32(&buffer[0x50u]);
    g_exfat_fat_length=FS_ReadLE32(&buffer[0x54u]);
    g_exfat_cluster_heap_start=g_fs_part_start + FS_ReadLE32(&buffer[0x58u]);
    g_exfat_cluster_count=FS_ReadLE32(&buffer[0x5Cu]);
    g_exfat_root_cluster=FS_ReadLE32(&buffer[0x60u]);
    g_fs_cluster_size_bytes=(unsigned long)g_fs_bytes_per_sector * g_fs_sectors_per_cluster;

    FS_Debug_Text("exFAT Found",60u);
    FS_Debug_UL("Part start",g_fs_part_start,80u);
    FS_Debug_UL("Bytes/Sector",g_fs_bytes_per_sector,100u);
    FS_Debug_UL("Sec/Cluster",g_fs_sectors_per_cluster,120u);
    FS_Debug_UL("Root Cluster",g_exfat_root_cluster,140u);
    FS_Debug_UL("Heap Start",g_exfat_cluster_heap_start,160u);
    return 1u;
}

static void FS_EXFAT_AppendName15(const unsigned char *entry,char *name)
{
    unsigned int i;
    unsigned int len;
    unsigned int ch;

    len=0u;
    while((len<259u)&&(name[len]!=0))
    {
        len++;
    }

    for(i=0u;i<15u;i++)
    {
        ch=FS_ReadLE16(&entry[2u + (i*2u)]);
        if(ch==0x0000u)
        {
            break;
        }
        if(ch==0xFFFFu)
        {
            break;
        }
        if(len<259u)
        {
            if(ch<0x80u)
            {
                name[len]=(char)ch;
            }
            else
            {
                name[len]='_';
            }
            len++;
            name[len]=0;
        }
    }
}

static unsigned int FS_EXFAT_ListDirectory(unsigned long long dir_id)
{
    unsigned long cluster;
    unsigned long sector;
    unsigned long sector_index;
    unsigned int entry_offset;
    unsigned char entry_type;
    unsigned char pending_secondary;
    unsigned int file_attr;
    unsigned char stream_flags;
    unsigned long first_cluster;
    unsigned long size_low;
    char name[260];
    unsigned char have_stream;
    unsigned char nofat;
    unsigned char type;
    unsigned long long object_id;
    unsigned long next_cluster;
    unsigned long guard_clusters;

    FS_Clear_Entries();
    cluster=(unsigned long)(dir_id & 0xFFFFFFFFull);
    nofat=(unsigned char)((dir_id >> 32) & 0x01ull);
    if(cluster<2ul)
    {
        cluster=g_exfat_root_cluster;
        nofat=0u;
    }

    pending_secondary=0u;
    file_attr=0u;
    stream_flags=0u;
    first_cluster=0ul;
    size_low=0ul;
    have_stream=0u;
    FS_ClearString(name,260u);

    guard_clusters=0ul;
    while((cluster>=2ul)&&(cluster<=(g_exfat_cluster_count+1ul))&&(guard_clusters<4096ul))
    {
        sector=FS_EXFAT_ClusterToSector(cluster);
        for(sector_index=0ul;sector_index<g_fs_sectors_per_cluster;sector_index++)
        {
            Read_Buffer(sector+sector_index,buffer);
            for(entry_offset=0;entry_offset<512;entry_offset+=32)
            {
                entry_type=buffer[entry_offset];
                if(entry_type==0x00u)
                {
                    return g_browser_entry_count;
                }

                if(pending_secondary!=0u)
                {
                    if(entry_type==0xC0u)
                    {
                        stream_flags=buffer[entry_offset+1u];
                        first_cluster=FS_ReadLE32(&buffer[entry_offset+20u]);
                        size_low=(unsigned long)FS_ReadLE64(&buffer[entry_offset+24u]);
                        have_stream=1u;
                    }
                    else if(entry_type==0xC1u)
                    {
                        FS_EXFAT_AppendName15(&buffer[entry_offset],name);
                    }

                    pending_secondary--;
                    if(pending_secondary==0u)
                    {
                        if((have_stream!=0u)&&(name[0]!=0))
                        {
                            FS_TrimTrailingName(name);
                            if((file_attr & 0x10u)!=0u)
                            {
                                type=VFS_TYPE_DIR;
                            }
                            else
                            {
                                type=FS_DetectFileTypeByName(name);
                            }
                            object_id=((unsigned long long)first_cluster) | (((unsigned long long)((stream_flags & 0x02u)!=0u)) << 32);
                            FS_Add_Entry(name,type,size_low,object_id,stream_flags);
                        }
                        FS_ClearString(name,260u);
                        have_stream=0u;
                        first_cluster=0ul;
                        size_low=0ul;
                        stream_flags=0u;
                    }
                    continue;
                }

                if(entry_type==0x85u)
                {
                    pending_secondary=buffer[entry_offset+1u];
                    file_attr=FS_ReadLE16(&buffer[entry_offset+4u]);
                    FS_ClearString(name,260u);
                    have_stream=0u;
                    first_cluster=0ul;
                    size_low=0ul;
                    stream_flags=0u;
                }
            }
        }

        if(nofat!=0u)
        {
            cluster++;
        }
        else
        {
            next_cluster=FS_EXFAT_NextCluster(cluster);
            if((next_cluster<2ul)||(FS_IsEOC_EXFAT(next_cluster)!=0u))
            {
                break;
            }
            cluster=next_cluster;
        }
        guard_clusters++;
    }

    return g_browser_entry_count;
}

static unsigned char FS_EXFAT_OpenFile(unsigned long long object_id,unsigned long size)
{
    FS_Reset_File_Handle();
    g_current_file.valid=1u;
    g_current_file.fs_type=FS_TYPE_EXFAT;
    g_current_file.start_cluster=(unsigned long)(object_id & 0xFFFFFFFFull);
    g_current_file.flags=(unsigned char)((object_id >> 32) & 0x01ull);
    g_current_file.size=size;
    return 1u;
}

static unsigned char FS_EXFAT_MapPos(unsigned long pos,unsigned long *sector,unsigned int *offset)
{
    unsigned long cluster_index;
    unsigned long cluster;
    unsigned long i;
    unsigned long byte_in_cluster;
    unsigned long sector_in_cluster;
    unsigned char nofat;

    cluster_index=pos / g_fs_cluster_size_bytes;
    byte_in_cluster=pos % g_fs_cluster_size_bytes;
    sector_in_cluster=byte_in_cluster / g_fs_bytes_per_sector;
    *offset=(unsigned int)(byte_in_cluster % g_fs_bytes_per_sector);
    nofat=g_current_file.flags & 0x01u;

    if(nofat!=0u)
    {
        cluster=g_current_file.start_cluster + cluster_index;
    }
    else
    {
        if((g_current_file.cluster_cache_valid!=0u)&&(cluster_index>=g_current_file.cached_cluster_index))
        {
            cluster=g_current_file.cached_cluster;
            i=g_current_file.cached_cluster_index;
        }
        else
        {
            cluster=g_current_file.start_cluster;
            i=0ul;
        }

        while(i<cluster_index)
        {
            cluster=FS_EXFAT_NextCluster(cluster);
            if((cluster<2ul)||(FS_IsEOC_EXFAT(cluster)!=0u))
            {
                return 0u;
            }
            i++;
        }

        g_current_file.cached_cluster=cluster;
        g_current_file.cached_cluster_index=cluster_index;
        g_current_file.cluster_cache_valid=1u;
    }

    *sector=FS_EXFAT_ClusterToSector(cluster) + sector_in_cluster;
    return 1u;
}

static unsigned char FS_NTFS_ApplyFixup(unsigned char *rec,unsigned int size)
{
    unsigned int usa_ofs;
    unsigned int usa_count;
    unsigned int i;
    unsigned int sector_end;

    usa_ofs=FS_ReadLE16(&rec[4]);
    usa_count=FS_ReadLE16(&rec[6]);
    if((usa_ofs+((unsigned int)usa_count*2u))>size)
    {
        return 0u;
    }

    for(i=1u;i<usa_count;i++)
    {
        sector_end=(unsigned int)(i * g_fs_bytes_per_sector);
        if(sector_end<2u)
        {
            return 0u;
        }
        rec[sector_end-2u]=rec[usa_ofs + (i*2u)];
        rec[sector_end-1u]=rec[usa_ofs + (i*2u) + 1u];
    }
    return 1u;
}

static unsigned char FS_NTFS_Init(void)
{
    signed char rec_code;
    signed char idx_code;

    g_fs_bytes_per_sector=FS_ReadLE16(&buffer[0x0Bu]);
    g_fs_sectors_per_cluster=(unsigned long)buffer[0x0Du];
    g_fs_cluster_size_bytes=(unsigned long)g_fs_bytes_per_sector * g_fs_sectors_per_cluster;
    g_ntfs_total_sectors=FS_ReadLE64(&buffer[0x28u]);
    g_ntfs_mft_lcn=FS_ReadLE64(&buffer[0x30u]);

    rec_code=(signed char)buffer[0x40u];
    if(rec_code>0)
    {
        g_ntfs_record_size=(unsigned int)((unsigned int)rec_code * g_fs_cluster_size_bytes);
    }
    else
    {
        g_ntfs_record_size=(unsigned int)(1u << (unsigned int)(-rec_code));
    }

    idx_code=(signed char)buffer[0x44u];
    if(idx_code>0)
    {
        g_ntfs_index_block_size=(unsigned int)((unsigned int)idx_code * g_fs_cluster_size_bytes);
    }
    else
    {
        g_ntfs_index_block_size=(unsigned int)(1u << (unsigned int)(-idx_code));
    }

    if(g_ntfs_record_size>NTFS_MAX_RECORD_SIZE)
    {
        return 0u;
    }
    if(g_ntfs_index_block_size>NTFS_MAX_RECORD_SIZE)
    {
        g_ntfs_index_block_size=NTFS_MAX_RECORD_SIZE;
    }

    FS_Debug_Text("NTFS Found",60u);
    FS_Debug_UL("Part start",g_fs_part_start,80u);
    FS_Debug_UL("Bytes/Sector",g_fs_bytes_per_sector,100u);
    FS_Debug_UL("Sec/Cluster",g_fs_sectors_per_cluster,120u);
    FS_Debug_UL("MFT LCN",(unsigned long)g_ntfs_mft_lcn,140u);
    FS_Debug_UL("Rec Size",g_ntfs_record_size,160u);
    return 1u;
}

static unsigned char FS_NTFS_ReadRecord(unsigned long long frn,unsigned char *out)
{
    unsigned long long byte_off;
    unsigned long sector;
    unsigned int sector_count;
    unsigned int i;

    byte_off=(g_ntfs_mft_lcn * g_fs_cluster_size_bytes) + (frn * (unsigned long long)g_ntfs_record_size);
    sector=(unsigned long)(g_fs_part_start + (unsigned long)(byte_off / g_fs_bytes_per_sector));
    sector_count=(unsigned int)(g_ntfs_record_size / g_fs_bytes_per_sector);

    for(i=0u;i<sector_count;i++)
    {
        Read_Buffer(sector + i,&out[i * g_fs_bytes_per_sector]);
    }

    if((out[0]!='F')||(out[1]!='I')||(out[2]!='L')||(out[3]!='E'))
    {
        return 0u;
    }

    if(FS_NTFS_ApplyFixup(out,g_ntfs_record_size)==0u)
    {
        return 0u;
    }

    return 1u;
}

static unsigned int FS_NTFS_FindEntryIndex(unsigned long long object_id)
{
    unsigned int i;
    for(i=1u;i<=g_browser_entry_count;i++)
    {
        if(g_browser_entries[i].object_id==object_id)
        {
            return i;
        }
    }
    return 0u;
}

static void FS_NTFS_AddIndexKey(const unsigned char *key,unsigned long long frn)
{
    unsigned char namespace_type;
    unsigned char name_len;
    unsigned int i;
    char name[VFS_NAME_LEN];
    unsigned long size;
    unsigned long flags;
    unsigned char type;

    namespace_type=key[0x41u];
    if(namespace_type==0x02u)
    {
        return;
    }

    if(FS_NTFS_FindEntryIndex(frn)!=0u)
    {
        return;
    }

    name_len=key[0x40u];
    FS_ClearString(name,VFS_NAME_LEN);
    for(i=0u;(i<name_len)&&(i<(VFS_NAME_LEN-1u));i++)
    {
        if(key[0x42u + (i*2u)]<0x80u)
        {
            name[i]=(char)key[0x42u + (i*2u)];
        }
        else
        {
            name[i]='_';
        }
    }
    name[i]=0;

    if(name[0]==0)
    {
        return;
    }

    flags=FS_ReadLE32(&key[0x38u]);
    size=(unsigned long)FS_ReadLE64(&key[0x30u]);
    if((flags & 0x10000000ul)!=0ul)
    {
        type=VFS_TYPE_DIR;
    }
    else
    {
        type=FS_DetectFileTypeByName(name);
    }

    FS_Add_Entry(name,type,size,frn,0u);
}

static void FS_NTFS_ParseIndexEntries(const unsigned char *p,unsigned int total_size)
{
    unsigned int pos;
    unsigned int entry_len;
    unsigned int key_len;
    unsigned char flags;
    unsigned long long frn;

    pos=0u;
    while((pos+16u)<=total_size)
    {
        frn=FS_ReadLE64(&p[pos+0u]) & 0x0000FFFFFFFFFFFFull;
        entry_len=FS_ReadLE16(&p[pos+8u]);
        key_len=FS_ReadLE16(&p[pos+10u]);
        flags=p[pos+12u];

        if(entry_len<16u)
        {
            break;
        }

        if((flags & 0x02u)!=0u)
        {
            break;
        }

        if((key_len>=0x42u)&&((pos+16u+key_len)<=total_size))
        {
            FS_NTFS_AddIndexKey(&p[pos+16u],frn);
        }

        pos=(unsigned int)(pos + entry_len);
    }
}

static unsigned char FS_NTFS_ParseRuns(const unsigned char *runlist,FS_NTFS_RUN *runs,unsigned char *run_count)
{
    unsigned char head;
    unsigned char len_size;
    unsigned char off_size;
    unsigned long long length;
    signed long long delta;
    signed long long current_lcn;
    unsigned char count;

    current_lcn=0ll;
    count=0u;
    while(1)
    {
        head=*runlist;
        runlist++;
        if(head==0u)
        {
            break;
        }

        len_size=(unsigned char)(head & 0x0Fu);
        off_size=(unsigned char)((head >> 4) & 0x0Fu);
        if((len_size==0u)||(count>=NTFS_MAX_RUNS))
        {
            return 0u;
        }

        length=(unsigned long long)FS_ReadSignedLE(runlist,len_size);
        runlist+=len_size;
        if(off_size!=0u)
        {
            delta=FS_ReadSignedLE(runlist,off_size);
        }
        else
        {
            delta=0ll;
        }
        runlist+=off_size;

        current_lcn+=delta;
        runs[count].lcn=(unsigned long long)current_lcn;
        runs[count].len=length;
        count++;
    }

    *run_count=count;
    return 1u;
}

static unsigned int FS_NTFS_FindAttr(const unsigned char *rec,unsigned long type,unsigned int start,unsigned char need_nonresident)
{
    unsigned int pos;
    unsigned long attr_type;
    unsigned int attr_len;

    pos=start;
    while((pos+16u)<g_ntfs_record_size)
    {
        attr_type=FS_ReadLE32(&rec[pos]);
        if(attr_type==0xFFFFFFFFul)
        {
            break;
        }
        attr_len=FS_ReadLE32(&rec[pos+4u]);
        if(attr_len<16u)
        {
            break;
        }
        if(attr_type==type)
        {
            if(rec[pos+8u]==need_nonresident)
            {
                return pos;
            }
        }
        pos=(unsigned int)(pos + attr_len);
    }
    return 0u;
}

static unsigned char FS_NTFS_ListDirectory(unsigned long long dir_frn)
{
    unsigned int attr_pos;
    unsigned int content_ofs;
    unsigned char *index_root;
    unsigned char *index_hdr;
    unsigned int entry_ofs;
    unsigned int total_size;
    unsigned char idx_flags;
    unsigned int i;
    unsigned int sec_per_index;
    unsigned int sec;
    unsigned int alloc_pos;
    unsigned int run_pos;
    FS_NTFS_RUN runs[NTFS_MAX_RUNS];
    unsigned char run_count;
    unsigned char r;
    unsigned long long remaining;
    unsigned long long lcn;
    unsigned long sector;

    FS_Clear_Entries();
    if(FS_NTFS_ReadRecord(dir_frn,g_ntfs_record_buf)==0u)
    {
        return 0u;
    }

    attr_pos=FS_NTFS_FindAttr(g_ntfs_record_buf,0x90ul,FS_ReadLE16(&g_ntfs_record_buf[20]),0u);
    if(attr_pos==0u)
    {
        return 0u;
    }

    content_ofs=FS_ReadLE16(&g_ntfs_record_buf[attr_pos+20u]);
    index_root=&g_ntfs_record_buf[attr_pos + content_ofs];
    index_hdr=&index_root[16u];
    entry_ofs=FS_ReadLE32(&index_hdr[0]);
    total_size=FS_ReadLE32(&index_hdr[4]);
    idx_flags=index_hdr[12u];
    if((entry_ofs<total_size)&&(total_size<1024u))
    {
        FS_NTFS_ParseIndexEntries(&index_hdr[entry_ofs],(unsigned int)(total_size-entry_ofs));
    }

    if((idx_flags & 0x01u)==0u)
    {
        return g_browser_entry_count;
    }

    alloc_pos=FS_NTFS_FindAttr(g_ntfs_record_buf,0xA0ul,FS_ReadLE16(&g_ntfs_record_buf[20]),1u);
    if(alloc_pos==0u)
    {
        return g_browser_entry_count;
    }

    run_pos=FS_ReadLE16(&g_ntfs_record_buf[alloc_pos+32u]);
    if(FS_NTFS_ParseRuns(&g_ntfs_record_buf[alloc_pos+run_pos],runs,&run_count)==0u)
    {
        return g_browser_entry_count;
    }

    sec_per_index=(unsigned int)(g_ntfs_index_block_size / g_fs_bytes_per_sector);
    for(r=0u;r<run_count;r++)
    {
        remaining=runs[r].len;
        lcn=runs[r].lcn;
        while(remaining!=0ull)
        {
            sector=(unsigned long)(g_fs_part_start + (unsigned long)(lcn * g_fs_sectors_per_cluster));
            for(sec=0u;sec<sec_per_index;sec++)
            {
                Read_Buffer(sector + sec,&g_ntfs_index_buf[sec * g_fs_bytes_per_sector]);
            }
            if((g_ntfs_index_buf[0]=='I')&&(g_ntfs_index_buf[1]=='N')&&(g_ntfs_index_buf[2]=='D')&&(g_ntfs_index_buf[3]=='X'))
            {
                if(FS_NTFS_ApplyFixup(g_ntfs_index_buf,g_ntfs_index_block_size)!=0u)
                {
                    index_hdr=&g_ntfs_index_buf[24u];
                    entry_ofs=FS_ReadLE32(&index_hdr[0]);
                    total_size=FS_ReadLE32(&index_hdr[4]);
                    if((entry_ofs<total_size)&&(total_size<g_ntfs_index_block_size))
                    {
                        FS_NTFS_ParseIndexEntries(&index_hdr[entry_ofs],(unsigned int)(total_size-entry_ofs));
                    }
                }
            }
            lcn++;
            remaining--;
        }
    }

    i=0u;
    return g_browser_entry_count;
}

static unsigned char FS_NTFS_OpenFile(unsigned long long frn)
{
    unsigned int attr_pos;
    unsigned int attr_start;
    unsigned int run_pos;
    unsigned int content_len;
    unsigned int content_ofs;

    FS_Reset_File_Handle();

    if(FS_NTFS_ReadRecord(frn,g_ntfs_record_buf)==0u)
    {
        return 0u;
    }

    attr_start=FS_ReadLE16(&g_ntfs_record_buf[20]);
    attr_pos=attr_start;
    while(attr_pos!=0u)
    {
        unsigned long attr_type;
        unsigned int attr_len;
        unsigned char nonresident;
        unsigned char name_len;

        attr_type=FS_ReadLE32(&g_ntfs_record_buf[attr_pos]);
        if(attr_type==0xFFFFFFFFul)
        {
            break;
        }
        attr_len=FS_ReadLE32(&g_ntfs_record_buf[attr_pos+4u]);
        if(attr_len<16u)
        {
            break;
        }
        nonresident=g_ntfs_record_buf[attr_pos+8u];
        name_len=g_ntfs_record_buf[attr_pos+9u];

        if((attr_type==0x80ul)&&(name_len==0u))
        {
            g_current_file.valid=1u;
            g_current_file.fs_type=FS_TYPE_NTFS;

            if(nonresident==0u)
            {
                content_len=FS_ReadLE32(&g_ntfs_record_buf[attr_pos+16u]);
                content_ofs=FS_ReadLE16(&g_ntfs_record_buf[attr_pos+20u]);
                if(content_len>FILE_RESIDENT_MAX)
                {
                    return 0u;
                }
                memcpy(g_current_file.resident_buffer,&g_ntfs_record_buf[attr_pos+content_ofs],content_len);
                g_current_file.resident_size=content_len;
                g_current_file.size=content_len;
                g_current_file.resident=1u;
                return 1u;
            }
            else
            {
                run_pos=FS_ReadLE16(&g_ntfs_record_buf[attr_pos+32u]);
                if(FS_NTFS_ParseRuns(&g_ntfs_record_buf[attr_pos+run_pos],g_current_file.runs,&g_current_file.run_count)==0u)
                {
                    return 0u;
                }
                g_current_file.size=(unsigned long)FS_ReadLE64(&g_ntfs_record_buf[attr_pos+48u]);
                g_current_file.resident=0u;
                return 1u;
            }
        }

        attr_pos=(unsigned int)(attr_pos + attr_len);
    }

    return 0u;
}

static unsigned char FS_NTFS_MapPos(unsigned long pos,unsigned long *sector,unsigned int *offset)
{
    unsigned long long cluster_index;
    unsigned long byte_in_cluster;
    unsigned long sector_in_cluster;
    unsigned char i;
    unsigned long long run_base;
    unsigned long long run_end;
    unsigned long long lcn;

    cluster_index=(unsigned long long)(pos / g_fs_cluster_size_bytes);
    byte_in_cluster=pos % g_fs_cluster_size_bytes;
    sector_in_cluster=byte_in_cluster / g_fs_bytes_per_sector;
    *offset=(unsigned int)(byte_in_cluster % g_fs_bytes_per_sector);

    run_base=0ull;
    for(i=0u;i<g_current_file.run_count;i++)
    {
        run_end=run_base + g_current_file.runs[i].len;
        if(cluster_index<run_end)
        {
            lcn=g_current_file.runs[i].lcn + (cluster_index-run_base);
            *sector=(unsigned long)(g_fs_part_start + (unsigned long)(lcn * g_fs_sectors_per_cluster) + sector_in_cluster);
            return 1u;
        }
        run_base=run_end;
    }

    return 0u;
}

unsigned char Init_FileSystem(void)
{
    FS_Reset_File_Handle();
    FS_Clear_Entries();

    if(FS_Detect_FileSystem()==0u)
    {
        return 0u;
    }

    Read_Buffer(g_fs_part_start,buffer);
    if(g_fs_type==FS_TYPE_FAT32)
    {
        return FS_FAT32_Init();
    }
    if(g_fs_type==FS_TYPE_EXFAT)
    {
        return FS_EXFAT_Init();
    }
    if(g_fs_type==FS_TYPE_NTFS)
    {
        return FS_NTFS_Init();
    }

    return 0u;
}

unsigned long long FS_Get_RootId(void)
{
    if(g_fs_type==FS_TYPE_FAT32)
    {
        return (unsigned long long)g_fat32_root_cluster;
    }
    if(g_fs_type==FS_TYPE_EXFAT)
    {
        return (unsigned long long)g_exfat_root_cluster;
    }
    if(g_fs_type==FS_TYPE_NTFS)
    {
        return 5ull;
    }
    return 0ull;
}

unsigned int FS_Open_DirectoryById(unsigned long long dir_id)
{
    g_current_dir_id=dir_id;
    if(g_fs_type==FS_TYPE_FAT32)
    {
        return FS_FAT32_ListDirectory((unsigned long)dir_id);
    }
    if(g_fs_type==FS_TYPE_EXFAT)
    {
        return FS_EXFAT_ListDirectory(dir_id);
    }
    if(g_fs_type==FS_TYPE_NTFS)
    {
        return FS_NTFS_ListDirectory(dir_id);
    }
    return 0u;
}

static unsigned char FS_Open_Entry_Raw(unsigned int index)
{
    unsigned long long object_id;
    unsigned long size;

    if((index<1u)||(index>g_browser_entry_count))
    {
        return 0u;
    }

    if(g_browser_entries[index].type==VFS_TYPE_DIR)
    {
        return 0u;
    }

    object_id=g_browser_entries[index].object_id;
    size=g_browser_entries[index].size;

    if(g_fs_type==FS_TYPE_FAT32)
    {
        return FS_FAT32_OpenFile((unsigned long)object_id,size);
    }
    if(g_fs_type==FS_TYPE_EXFAT)
    {
        return FS_EXFAT_OpenFile(object_id,size);
    }
    if(g_fs_type==FS_TYPE_NTFS)
    {
        return FS_NTFS_OpenFile(object_id);
    }
    return 0u;
}

unsigned char FS_Read_CurrentFile_Byte(unsigned long pos,unsigned char *value);

static unsigned char FS_FileStartsAsAVI(unsigned int index)
{
    unsigned char hdr[12];
    unsigned int i;

    if(FS_Open_Entry_Raw(index)==0u)
    {
        return 0u;
    }

    if(g_current_file.size<12ul)
    {
        return 0u;
    }

    for(i=0u;i<12u;i++)
    {
        if(FS_Read_CurrentFile_Byte((unsigned long)i,&hdr[i])==0u)
        {
            return 0u;
        }
    }

    if((hdr[0]=='R')&&(hdr[1]=='I')&&(hdr[2]=='F')&&(hdr[3]=='F')&&
       (hdr[8]=='A')&&(hdr[9]=='V')&&(hdr[10]=='I')&&(hdr[11]==' '))
    {
        return 1u;
    }

    return 0u;
}

unsigned char FS_Get_Entry_Type(unsigned int index)
{
    if((index<1u)||(index>g_browser_entry_count))
    {
        return 0u;
    }

    if(g_browser_entries[index].type==VFS_TYPE_DIR)
    {
        return VFS_TYPE_DIR;
    }

    if((g_browser_entries[index].type==VFS_TYPE_AVI)||
       (g_browser_entries[index].type==VFS_TYPE_JPEG)||
       (g_browser_entries[index].type==VFS_TYPE_BMP)||
       (g_browser_entries[index].type==VFS_TYPE_MOD)||
       (g_browser_entries[index].type==VFS_TYPE_WAV)||
       (g_browser_entries[index].type==VFS_TYPE_MP3))
    {
        return g_browser_entries[index].type;
    }

    g_browser_entries[index].type=FS_DetectFileTypeByName(g_browser_entries[index].name);

    if((g_browser_entries[index].type==VFS_TYPE_FILE)&&(FS_FileStartsAsAVI(index)!=0u))
    {
        g_browser_entries[index].type=VFS_TYPE_AVI;
    }

    return g_browser_entries[index].type;
}

void FS_Get_Entry_Name(unsigned int index,char *txtbuff)
{
    if((index<1u)||(index>g_browser_entry_count))
    {
        txtbuff[0]=0;
        return;
    }
    FS_CopyName(txtbuff,g_browser_entries[index].name);
}

unsigned long FS_Get_Entry_Size(unsigned int index)
{
    if((index<1u)||(index>g_browser_entry_count))
    {
        return 0ul;
    }
    return g_browser_entries[index].size;
}

unsigned long long FS_Get_Entry_Id(unsigned int index)
{
    if((index<1u)||(index>g_browser_entry_count))
    {
        return 0ull;
    }
    return g_browser_entries[index].object_id;
}

unsigned char FS_Open_File_By_Index(unsigned int index)
{
    unsigned char type;

    if((index<1u)||(index>g_browser_entry_count))
    {
        return 0u;
    }

    type=FS_Get_Entry_Type(index);
    if(type==VFS_TYPE_DIR)
    {
        return 0u;
    }

    return FS_Open_Entry_Raw(index);
}

unsigned long FS_Get_CurrentFile_Size(void)
{
    return g_current_file.size;
}

unsigned char FS_Read_CurrentFile_Byte(unsigned long pos,unsigned char *value)
{
    unsigned long sector;
    unsigned int offset;

    if((g_current_file.valid==0u)||(pos>=g_current_file.size))
    {
        return 0u;
    }

    if(g_current_file.resident!=0u)
    {
        if(pos>=g_current_file.resident_size)
        {
            return 0u;
        }
        *value=g_current_file.resident_buffer[pos];
        return 1u;
    }

    if(g_current_file.fs_type==FS_TYPE_FAT32)
    {
        if(FS_FAT32_MapPos(pos,&sector,&offset)==0u)
        {
            return 0u;
        }
    }
    else if(g_current_file.fs_type==FS_TYPE_EXFAT)
    {
        if(FS_EXFAT_MapPos(pos,&sector,&offset)==0u)
        {
            return 0u;
        }
    }
    else if(g_current_file.fs_type==FS_TYPE_NTFS)
    {
        if(FS_NTFS_MapPos(pos,&sector,&offset)==0u)
        {
            return 0u;
        }
    }
    else
    {
        return 0u;
    }

    if((g_current_file.sector_cache_valid==0u)||(g_current_file.cached_sector_number!=sector))
    {
        Read_Buffer(sector,g_current_file.sector_buffer);
        g_current_file.cached_sector_number=sector;
        g_current_file.sector_cache_valid=1u;
    }

    *value=g_current_file.sector_buffer[offset];
    return 1u;
}

void FS_Get_Type_Name(char *txtbuff)
{
    if(g_fs_type==FS_TYPE_FAT32)
    {
        FS_CopyName(txtbuff,"FAT32");
        return;
    }
    if(g_fs_type==FS_TYPE_EXFAT)
    {
        FS_CopyName(txtbuff,"exFAT");
        return;
    }
    if(g_fs_type==FS_TYPE_NTFS)
    {
        FS_CopyName(txtbuff,"NTFS");
        return;
    }
    FS_CopyName(txtbuff,"UNKNOWN");
}

unsigned char FS_Get_Type(void)
{
    return g_fs_type;
}

#endif
