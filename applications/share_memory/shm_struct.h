#ifndef SHM_STRUCT_H
#define SHM_STRUCT_H

#include "shm_model.h"
#include "shm_data.h"
#pragma pack(4)
// 共享内存头区，1024字节
#ifndef SHM_VERSION
#define SHM_VERSION             69             // 跟随SVN，注意，每次提交必需修改这个值
#endif

#define SHM_HDR_SIZE			2048
#define SHM_MAGIC_NUMBER		0x00455347      // GSE
#define SHM_INITED_FLAG			0x1234ABCD

typedef struct
{
    DWORD	magic;                          // must be SHM_MAGIC_NUMBER
    DWORD	version;                        // 代码段SVN号，若使用的shm接口的SHM_VERSION与内存里的version不一致则需要注意
    DWORD	size;                           // =sizeof(total)

    DWORD	shm_modle_offset;               // = offsetof(tdsShmFrame，modle)
    DWORD	shm_modle_size;                 // = sizeof(tdsShmModle)

    DWORD	shm_8600_data_offset;
    DWORD	shm_8600_data_size;

    DWORD	uptime;                         // 上电时间

    DWORD	nowtime;                        // 当前时间

    DWORD	res[512-22];                    //预留的，注意每次调整时必需修改

}tdsShmHdr;


typedef struct
{
    /*  共享内存头   */
    tdsShmHdr           hdr;

    /***********************模型及配置区************************/
    /*  模型区 */
    tdsShmModle         modle;

    /***********************实时数据区************************/
    /*  管理核实时数据部分   */
    tds8600DataFrame    shm_8600_data_frame;

}tdsShmFrame;

#endif // SHM_HDR_H
