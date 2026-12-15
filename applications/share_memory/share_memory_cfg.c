#include "share_memory_cfg.h"

#include "share_memory.h"

#include "event_deal.h"



struct shm_cfg_str shm_up_cfg[SHARE_MEMORY_UP_SIZE] = {0};

struct shm_cfg_str shm_down_cfg[SHARE_MEMORY_DOWN_SIZE] = {0};

char *share_memory_cfg[SHARE_MEMORY_UP_SIZE] = {
    TO_STR(RTThread_Tick),      // 裸核心跳
    TO_STR(RTThread_status),    // 系统运行状态
    TO_STR(RTThread_Ver),       // 裸核软件版本
    TO_STR(All_Power_Pa),   // A相全波有功功率
    TO_STR(All_Power_Pb),   // B相全波有功功率
    TO_STR(All_Power_Pc),   // C相全波有功功率
    TO_STR(All_Power_PtP),  // 合相全波正向有功功率
    TO_STR(All_Power_PtN),  // 合相全波反向有功功率
    TO_STR(All_Power_Qa),   // A相全波无功功率
    TO_STR(All_Power_Qb),   // B相全波无功功率
    TO_STR(All_Power_Qc),   // C相全波无功功率
    TO_STR(All_Power_QP),   // 合相全波正向无功功率
    TO_STR(All_Power_QN),   // 合相全波反向无功功率
    TO_STR(All_Power_Sa),   // A相全波视在功率
    TO_STR(All_Power_Sb),   // B相全波视在功率
    TO_STR(All_Power_Sc),   // C相全波视在功率
    TO_STR(All_Power_St),   // 合相全波视在功率
    TO_STR(All_RMS_Ua),     // A相全波电压有效值
    TO_STR(All_RMS_Ub),     // B相全波电压有效值
    TO_STR(All_RMS_Uc),     // C相全波电压有效值
    TO_STR(All_RMS_Ia),     // A相全波电流有效值
    TO_STR(All_RMS_Ib),     // B相全波电流有效值
    TO_STR(All_RMS_Ic),     // C相全波电流有效值
    TO_STR(All_RMS_In),     // 合线全波电流有效值
    TO_STR(RMS_Ut),         // 电压矢量和有效值
    TO_STR(RMS_It),         // 电流矢量和有效值
    TO_STR(RMS_UAB),        // AB线电压有效值
    TO_STR(RMS_UBC),        // BC线电压有效值
    TO_STR(RMS_UCA),        // CA线电压有效值
    TO_STR(FreqUa),         // A相电压频率
    TO_STR(FreqUb),         // B相电压频率
    TO_STR(FreqUc),         // C相电压频率
    TO_STR(FreqU),          // 合相电压频率
    TO_STR(All_PFa),        // A相全波功率因数
    TO_STR(All_PFb),        // B相全波功率因数
    TO_STR(All_PFc),        // C相全波功率因数
    TO_STR(All_PFt),        // 合相全波功率因数
    TO_STR(YUa),            // A相电压角度
    TO_STR(YUb),            // B相电压角度
    TO_STR(YUc),            // C相电压角度
    TO_STR(YIa),            // A相电流角度
    TO_STR(YIb),            // B相电流角度
    TO_STR(YIc),            // C相电流角度
    TO_STR(YIn),            // 合线电流角度
    TO_STR(All_EnergyPos_Pa), // A相全波正向有功电能
    TO_STR(All_EnergyPos_Pb), // B相全波正向有功电能
    TO_STR(All_EnergyPos_Pc), // C相全波正向有功电能
    TO_STR(All_EnergyPos_Pt), // T相全波正向有功电能
    TO_STR(EnergyPos_Qa),     // A相正向无功电能
    TO_STR(EnergyPos_Qb),     // B相正向无功电能
    TO_STR(EnergyPos_Qc),     // C相正向无功电能
    TO_STR(EnergyPos_Qt),     // T相正向无功电能
    TO_STR(Energy_Sa),        // A相视在电能
    TO_STR(Energy_Sb),        // B相视在电能
    TO_STR(Energy_Sc),        // C相视在电能
    TO_STR(Energy_St),        // T相视在电能
    TO_STR(All_EnergyNeg_Pa), // A相全波反向有功电能
    TO_STR(All_EnergyNeg_Pb), // B相全波反向有功电能
    TO_STR(All_EnergyNeg_Pc), // C相全波反向有功电能
    TO_STR(All_EnergyNeg_Pt), // T相全波反向有功电能
    TO_STR(EnergyNeg_Qa),     // A相反向无功电能
    TO_STR(EnergyNeg_Qb),     // B相反向无功电能
    TO_STR(EnergyNeg_Qc),     // C相反向无功电能
    TO_STR(EnergyNeg_Qt),     // T相反向无功电能
    TO_STR(Fund_RMS_Ua),      // A相基波电压有效值
    TO_STR(Fund_RMS_Ub),      // B相基波电压有效值
    TO_STR(Fund_RMS_Uc),      // C相基波电压有效值
    TO_STR(Fund_RMS_Ia),      // A相基波电流有效值
    TO_STR(Fund_RMS_Ib),      // B相基波电流有效值
    TO_STR(Fund_RMS_Ic),      // C相基波电流有效值
    TO_STR(Fund_RMS_In),      // 零线基波电流有效值
    TO_STR(YUab),             // AB相电压角度
    TO_STR(YUbc),             // BC相电压角度
    TO_STR(YUca),             // CA相电压角度
    TO_STR(YUaUb),            // UaUb相位角
    TO_STR(YUcUa),            // UcUa相位角
    TO_STR(YUbUc),            // UbUc相位角
    TO_STR(YUaIa),            // A相电压电流角度
    TO_STR(YUbIb),            // B相电压电流角度
    TO_STR(YUcIc),            // C相电压电流角度
    TO_STR(U_Pos),            // 电压正序
    TO_STR(U_Neg),            // 电压负序
    TO_STR(U_Zero),             // 电压零序
    TO_STR(I_Pos),              // 电流正序
    TO_STR(I_Neg),              // 电流负序
    TO_STR(I_Zero),             // 电流零序
    TO_STR(ua_deviation),       // A相电压偏差
    TO_STR(ub_deviation),       // B相电压偏差
    TO_STR(uc_deviation),       // C相电压偏差
    TO_STR(I_Unbalance_Neg),    // 电流负序不平衡度
    TO_STR(I_Unbalance_Zero),   // 电流零序不平衡度
    TO_STR(U_Unbalance_Neg),    // 电压负序不平衡度
    TO_STR(U_Unbalance_Zero),    // 电压零序不平衡度

    TO_STR(Ua_HRat_H02),        // A相电压02次谐波含有率
    TO_STR(Ua_HRat_H03),        // A相电压03次谐波含有率
    TO_STR(Ua_HRat_H04),        // A相电压04次谐波含有率
    TO_STR(Ua_HRat_H05),        // A相电压05次谐波含有率
    TO_STR(Ua_HRat_H06),        // A相电压06次谐波含有率
    TO_STR(Ua_HRat_H07),        // A相电压07次谐波含有率
    TO_STR(Ua_HRat_H08),        // A相电压08次谐波含有率
    TO_STR(Ua_HRat_H09),        // A相电压09次谐波含有率
    TO_STR(Ua_HRat_H10),        // A相电压10次谐波含有率
    TO_STR(Ua_HRat_H11),        // A相电压11次谐波含有率
    TO_STR(Ua_HRat_H12),        // A相电压12次谐波含有率
    TO_STR(Ua_HRat_H13),        // A相电压13次谐波含有率
    TO_STR(Ua_HRat_H14),        // A相电压14次谐波含有率
    TO_STR(Ua_HRat_H15),        // A相电压15次谐波含有率
    TO_STR(Ua_HRat_H16),        // A相电压16次谐波含有率
    TO_STR(Ua_HRat_H17),        // A相电压17次谐波含有率
    TO_STR(Ua_HRat_H18),        // A相电压18次谐波含有率
    TO_STR(Ua_HRat_H19),        // A相电压19次谐波含有率
    TO_STR(Ua_HRat_H20),        // A相电压20次谐波含有率
    TO_STR(Ua_HRat_H21),        // A相电压21次谐波含有率
    TO_STR(Ua_HRat_H22),        // A相电压22次谐波含有率
    TO_STR(Ua_HRat_H23),        // A相电压23次谐波含有率
    TO_STR(Ua_HRat_H24),        // A相电压24次谐波含有率
    TO_STR(Ua_HRat_H25),        // A相电压25次谐波含有率
    TO_STR(Ua_HRat_H26),        // A相电压26次谐波含有率
    TO_STR(Ua_HRat_H27),        // A相电压27次谐波含有率
    TO_STR(Ua_HRat_H28),        // A相电压28次谐波含有率
    TO_STR(Ua_HRat_H29),        // A相电压29次谐波含有率
    TO_STR(Ua_HRat_H30),        // A相电压30次谐波含有率
    TO_STR(Ua_HRat_H31),        // A相电压31次谐波含有率

    TO_STR(Ub_HRat_H02),        // B相电压02次谐波含有率
    TO_STR(Ub_HRat_H03),        // B相电压03次谐波含有率
    TO_STR(Ub_HRat_H04),        // B相电压04次谐波含有率
    TO_STR(Ub_HRat_H05),        // B相电压05次谐波含有率
    TO_STR(Ub_HRat_H06),        // B相电压06次谐波含有率
    TO_STR(Ub_HRat_H07),        // B相电压07次谐波含有率
    TO_STR(Ub_HRat_H08),        // B相电压08次谐波含有率
    TO_STR(Ub_HRat_H09),        // B相电压09次谐波含有率
    TO_STR(Ub_HRat_H10),        // B相电压10次谐波含有率
    TO_STR(Ub_HRat_H11),        // B相电压11次谐波含有率
    TO_STR(Ub_HRat_H12),        // B相电压12次谐波含有率
    TO_STR(Ub_HRat_H13),        // B相电压13次谐波含有率
    TO_STR(Ub_HRat_H14),        // B相电压14次谐波含有率
    TO_STR(Ub_HRat_H15),        // B相电压15次谐波含有率
    TO_STR(Ub_HRat_H16),        // B相电压16次谐波含有率
    TO_STR(Ub_HRat_H17),        // B相电压17次谐波含有率
    TO_STR(Ub_HRat_H18),        // B相电压18次谐波含有率
    TO_STR(Ub_HRat_H19),        // B相电压19次谐波含有率
    TO_STR(Ub_HRat_H20),        // B相电压20次谐波含有率
    TO_STR(Ub_HRat_H21),        // B相电压21次谐波含有率
    TO_STR(Ub_HRat_H22),        // B相电压22次谐波含有率
    TO_STR(Ub_HRat_H23),        // B相电压23次谐波含有率
    TO_STR(Ub_HRat_H24),        // B相电压24次谐波含有率
    TO_STR(Ub_HRat_H25),        // B相电压25次谐波含有率
    TO_STR(Ub_HRat_H26),        // B相电压26次谐波含有率
    TO_STR(Ub_HRat_H27),        // B相电压27次谐波含有率
    TO_STR(Ub_HRat_H28),        // B相电压28次谐波含有率
    TO_STR(Ub_HRat_H29),        // B相电压29次谐波含有率
    TO_STR(Ub_HRat_H30),        // B相电压30次谐波含有率
    TO_STR(Ub_HRat_H31),        // B相电压31次谐波含有率

    TO_STR(UC_HRat_H02),        // C相电压02次谐波含有率
    TO_STR(UC_HRat_H03),        // C相电压03次谐波含有率
    TO_STR(UC_HRat_H04),        // C相电压04次谐波含有率
    TO_STR(UC_HRat_H05),        // C相电压05次谐波含有率
    TO_STR(UC_HRat_H06),        // C相电压06次谐波含有率
    TO_STR(UC_HRat_H07),        // C相电压07次谐波含有率
    TO_STR(UC_HRat_H08),        // C相电压08次谐波含有率
    TO_STR(UC_HRat_H09),        // C相电压09次谐波含有率
    TO_STR(UC_HRat_H10),        // C相电压10次谐波含有率
    TO_STR(UC_HRat_H11),        // C相电压11次谐波含有率
    TO_STR(UC_HRat_H12),        // C相电压12次谐波含有率
    TO_STR(UC_HRat_H13),        // C相电压13次谐波含有率
    TO_STR(UC_HRat_H14),        // C相电压14次谐波含有率
    TO_STR(UC_HRat_H15),        // C相电压15次谐波含有率
    TO_STR(UC_HRat_H16),        // C相电压16次谐波含有率
    TO_STR(UC_HRat_H17),        // C相电压17次谐波含有率
    TO_STR(UC_HRat_H18),        // C相电压18次谐波含有率
    TO_STR(UC_HRat_H19),        // C相电压19次谐波含有率
    TO_STR(UC_HRat_H20),        // C相电压20次谐波含有率
    TO_STR(UC_HRat_H21),        // C相电压21次谐波含有率
    TO_STR(UC_HRat_H22),        // C相电压22次谐波含有率
    TO_STR(UC_HRat_H23),        // C相电压23次谐波含有率
    TO_STR(UC_HRat_H24),        // C相电压24次谐波含有率
    TO_STR(UC_HRat_H25),        // C相电压25次谐波含有率
    TO_STR(UC_HRat_H26),        // C相电压26次谐波含有率
    TO_STR(UC_HRat_H27),        // C相电压27次谐波含有率
    TO_STR(UC_HRat_H28),        // C相电压28次谐波含有率
    TO_STR(UC_HRat_H29),        // C相电压29次谐波含有率
    TO_STR(UC_HRat_H30),        // C相电压30次谐波含有率
    TO_STR(UC_HRat_H31),        // C相电压31次谐波含有率   

    TO_STR(Ia_HRat_H02),        // A相电流02次谐波含有率
    TO_STR(Ia_HRat_H03),        // A相电流03次谐波含有率
    TO_STR(Ia_HRat_H04),        // A相电流04次谐波含有率
    TO_STR(Ia_HRat_H05),        // A相电流05次谐波含有率
    TO_STR(Ia_HRat_H06),        // A相电流06次谐波含有率
    TO_STR(Ia_HRat_H07),        // A相电流07次谐波含有率
    TO_STR(Ia_HRat_H08),        // A相电流08次谐波含有率
    TO_STR(Ia_HRat_H09),        // A相电流09次谐波含有率
    TO_STR(Ia_HRat_H10),        // A相电流10次谐波含有率
    TO_STR(Ia_HRat_H11),        // A相电流11次谐波含有率
    TO_STR(Ia_HRat_H12),        // A相电流12次谐波含有率
    TO_STR(Ia_HRat_H13),        // A相电流13次谐波含有率
    TO_STR(Ia_HRat_H14),        // A相电流14次谐波含有率
    TO_STR(Ia_HRat_H15),        // A相电流15次谐波含有率
    TO_STR(Ia_HRat_H16),        // A相电流16次谐波含有率
    TO_STR(Ia_HRat_H17),        // A相电流17次谐波含有率
    TO_STR(Ia_HRat_H18),        // A相电流18次谐波含有率
    TO_STR(Ia_HRat_H19),        // A相电流19次谐波含有率
    TO_STR(Ia_HRat_H20),        // A相电流20次谐波含有率
    TO_STR(Ia_HRat_H21),        // A相电流21次谐波含有率
    TO_STR(Ia_HRat_H22),        // A相电流22次谐波含有率
    TO_STR(Ia_HRat_H23),        // A相电流23次谐波含有率
    TO_STR(Ia_HRat_H24),        // A相电流24次谐波含有率
    TO_STR(Ia_HRat_H25),        // A相电流25次谐波含有率
    TO_STR(Ia_HRat_H26),        // A相电流26次谐波含有率
    TO_STR(Ia_HRat_H27),        // A相电流27次谐波含有率
    TO_STR(Ia_HRat_H28),        // A相电流28次谐波含有率
    TO_STR(Ia_HRat_H29),        // A相电流29次谐波含有率
    TO_STR(Ia_HRat_H30),        // A相电流30次谐波含有率
    TO_STR(Ia_HRat_H31),        // A相电流31次谐波含有率

    TO_STR(Ib_HRat_H02),        // B相电流02次谐波含有率
    TO_STR(Ib_HRat_H03),        // B相电流03次谐波含有率
    TO_STR(Ib_HRat_H04),        // B相电流04次谐波含有率
    TO_STR(Ib_HRat_H05),        // B相电流05次谐波含有率
    TO_STR(Ib_HRat_H06),        // B相电流06次谐波含有率
    TO_STR(Ib_HRat_H07),        // B相电流07次谐波含有率
    TO_STR(Ib_HRat_H08),        // B相电流08次谐波含有率
    TO_STR(Ib_HRat_H09),        // B相电流09次谐波含有率
    TO_STR(Ib_HRat_H10),        // B相电流10次谐波含有率
    TO_STR(Ib_HRat_H11),        // B相电流11次谐波含有率
    TO_STR(Ib_HRat_H12),        // B相电流12次谐波含有率
    TO_STR(Ib_HRat_H13),        // B相电流13次谐波含有率
    TO_STR(Ib_HRat_H14),        // B相电流14次谐波含有率
    TO_STR(Ib_HRat_H15),        // B相电流15次谐波含有率
    TO_STR(Ib_HRat_H16),        // B相电流16次谐波含有率
    TO_STR(Ib_HRat_H17),        // B相电流17次谐波含有率
    TO_STR(Ib_HRat_H18),        // B相电流18次谐波含有率
    TO_STR(Ib_HRat_H19),        // B相电流19次谐波含有率
    TO_STR(Ib_HRat_H20),        // B相电流20次谐波含有率
    TO_STR(Ib_HRat_H21),        // B相电流21次谐波含有率
    TO_STR(Ib_HRat_H22),        // B相电流22次谐波含有率
    TO_STR(Ib_HRat_H23),        // B相电流23次谐波含有率
    TO_STR(Ib_HRat_H24),        // B相电流24次谐波含有率
    TO_STR(Ib_HRat_H25),        // B相电流25次谐波含有率
    TO_STR(Ib_HRat_H26),        // B相电流26次谐波含有率
    TO_STR(Ib_HRat_H27),        // B相电流27次谐波含有率
    TO_STR(Ib_HRat_H28),        // B相电流28次谐波含有率
    TO_STR(Ib_HRat_H29),        // B相电流29次谐波含有率
    TO_STR(Ib_HRat_H30),        // B相电流30次谐波含有率
    TO_STR(Ib_HRat_H31),        // B相电流31次谐波含有率

    TO_STR(IC_HRat_H02),        // C相电流02次谐波含有率
    TO_STR(IC_HRat_H03),        // C相电流03次谐波含有率
    TO_STR(IC_HRat_H04),        // C相电流04次谐波含有率
    TO_STR(IC_HRat_H05),        // C相电流05次谐波含有率
    TO_STR(IC_HRat_H06),        // C相电流06次谐波含有率
    TO_STR(IC_HRat_H07),        // C相电流07次谐波含有率
    TO_STR(IC_HRat_H08),        // C相电流08次谐波含有率
    TO_STR(IC_HRat_H09),        // C相电流09次谐波含有率
    TO_STR(IC_HRat_H10),        // C相电流10次谐波含有率
    TO_STR(IC_HRat_H11),        // C相电流11次谐波含有率
    TO_STR(IC_HRat_H12),        // C相电流12次谐波含有率
    TO_STR(IC_HRat_H13),        // C相电流13次谐波含有率
    TO_STR(IC_HRat_H14),        // C相电流14次谐波含有率
    TO_STR(IC_HRat_H15),        // C相电流15次谐波含有率
    TO_STR(IC_HRat_H16),        // C相电流16次谐波含有率
    TO_STR(IC_HRat_H17),        // C相电流17次谐波含有率
    TO_STR(IC_HRat_H18),        // C相电流18次谐波含有率
    TO_STR(IC_HRat_H19),        // C相电流19次谐波含有率
    TO_STR(IC_HRat_H20),        // C相电流20次谐波含有率
    TO_STR(IC_HRat_H21),        // C相电流21次谐波含有率
    TO_STR(IC_HRat_H22),        // C相电流22次谐波含有率
    TO_STR(IC_HRat_H23),        // C相电流23次谐波含有率
    TO_STR(IC_HRat_H24),        // C相电流24次谐波含有率
    TO_STR(IC_HRat_H25),        // C相电流25次谐波含有率
    TO_STR(IC_HRat_H26),        // C相电流26次谐波含有率
    TO_STR(IC_HRat_H27),        // C相电流27次谐波含有率
    TO_STR(IC_HRat_H28),        // C相电流28次谐波含有率
    TO_STR(IC_HRat_H29),        // C相电流29次谐波含有率
    TO_STR(IC_HRat_H30),        // C相电流30次谐波含有率
    TO_STR(IC_HRat_H31),        // C相电流31次谐波含有率     

    TO_STR(Ua_HV_H02),        // A相电压02次谐波有效值
    TO_STR(Ua_HV_H03),        // A相电压03次谐波有效值
    TO_STR(Ua_HV_H04),        // A相电压04次谐波有效值
    TO_STR(Ua_HV_H05),        // A相电压05次谐波有效值
    TO_STR(Ua_HV_H06),        // A相电压06次谐波有效值
    TO_STR(Ua_HV_H07),        // A相电压07次谐波有效值
    TO_STR(Ua_HV_H08),        // A相电压08次谐波有效值
    TO_STR(Ua_HV_H09),        // A相电压09次谐波有效值
    TO_STR(Ua_HV_H10),        // A相电压10次谐波有效值
    TO_STR(Ua_HV_H11),        // A相电压11次谐波有效值
    TO_STR(Ua_HV_H12),        // A相电压12次谐波有效值
    TO_STR(Ua_HV_H13),        // A相电压13次谐波有效值
    TO_STR(Ua_HV_H14),        // A相电压14次谐波有效值
    TO_STR(Ua_HV_H15),        // A相电压15次谐波有效值
    TO_STR(Ua_HV_H16),        // A相电压16次谐波有效值
    TO_STR(Ua_HV_H17),        // A相电压17次谐波有效值
    TO_STR(Ua_HV_H18),        // A相电压18次谐波有效值
    TO_STR(Ua_HV_H19),        // A相电压19次谐波有效值
    TO_STR(Ua_HV_H20),        // A相电压20次谐波有效值
    TO_STR(Ua_HV_H21),        // A相电压21次谐波有效值
    TO_STR(Ua_HV_H22),        // A相电压22次谐波有效值
    TO_STR(Ua_HV_H23),        // A相电压23次谐波有效值
    TO_STR(Ua_HV_H24),        // A相电压24次谐波有效值
    TO_STR(Ua_HV_H25),        // A相电压25次谐波有效值
    TO_STR(Ua_HV_H26),        // A相电压26次谐波有效值
    TO_STR(Ua_HV_H27),        // A相电压27次谐波有效值
    TO_STR(Ua_HV_H28),        // A相电压28次谐波有效值
    TO_STR(Ua_HV_H29),        // A相电压29次谐波有效值
    TO_STR(Ua_HV_H30),        // A相电压30次谐波有效值
    TO_STR(Ua_HV_H31),        // A相电压31次谐波有效值

    TO_STR(Ub_HV_H02),        // B相电压02次谐波有效值
    TO_STR(Ub_HV_H03),        // B相电压03次谐波有效值
    TO_STR(Ub_HV_H04),        // B相电压04次谐波有效值
    TO_STR(Ub_HV_H05),        // B相电压05次谐波有效值
    TO_STR(Ub_HV_H06),        // B相电压06次谐波有效值
    TO_STR(Ub_HV_H07),        // B相电压07次谐波有效值
    TO_STR(Ub_HV_H08),        // B相电压08次谐波有效值
    TO_STR(Ub_HV_H09),        // B相电压09次谐波有效值
    TO_STR(Ub_HV_H10),        // B相电压10次谐波有效值
    TO_STR(Ub_HV_H11),        // B相电压11次谐波有效值
    TO_STR(Ub_HV_H12),        // B相电压12次谐波有效值
    TO_STR(Ub_HV_H13),        // B相电压13次谐波有效值
    TO_STR(Ub_HV_H14),        // B相电压14次谐波有效值
    TO_STR(Ub_HV_H15),        // B相电压15次谐波有效值
    TO_STR(Ub_HV_H16),        // B相电压16次谐波有效值
    TO_STR(Ub_HV_H17),        // B相电压17次谐波有效值
    TO_STR(Ub_HV_H18),        // B相电压18次谐波有效值
    TO_STR(Ub_HV_H19),        // B相电压19次谐波有效值
    TO_STR(Ub_HV_H20),        // B相电压20次谐波有效值
    TO_STR(Ub_HV_H21),        // B相电压21次谐波有效值
    TO_STR(Ub_HV_H22),        // B相电压22次谐波有效值
    TO_STR(Ub_HV_H23),        // B相电压23次谐波有效值
    TO_STR(Ub_HV_H24),        // B相电压24次谐波有效值
    TO_STR(Ub_HV_H25),        // B相电压25次谐波有效值
    TO_STR(Ub_HV_H26),        // B相电压26次谐波有效值
    TO_STR(Ub_HV_H27),        // B相电压27次谐波有效值
    TO_STR(Ub_HV_H28),        // B相电压28次谐波有效值
    TO_STR(Ub_HV_H29),        // B相电压29次谐波有效值
    TO_STR(Ub_HV_H30),        // B相电压30次谐波有效值
    TO_STR(Ub_HV_H31),        // B相电压31次谐波有效值

    TO_STR(UC_HV_H02),        // C相电压02次谐波有效值
    TO_STR(UC_HV_H03),        // C相电压03次谐波有效值
    TO_STR(UC_HV_H04),        // C相电压04次谐波有效值
    TO_STR(UC_HV_H05),        // C相电压05次谐波有效值
    TO_STR(UC_HV_H06),        // C相电压06次谐波有效值
    TO_STR(UC_HV_H07),        // C相电压07次谐波有效值
    TO_STR(UC_HV_H08),        // C相电压08次谐波有效值
    TO_STR(UC_HV_H09),        // C相电压09次谐波有效值
    TO_STR(UC_HV_H10),        // C相电压10次谐波有效值
    TO_STR(UC_HV_H11),        // C相电压11次谐波有效值
    TO_STR(UC_HV_H12),        // C相电压12次谐波有效值
    TO_STR(UC_HV_H13),        // C相电压13次谐波有效值
    TO_STR(UC_HV_H14),        // C相电压14次谐波有效值
    TO_STR(UC_HV_H15),        // C相电压15次谐波有效值
    TO_STR(UC_HV_H16),        // C相电压16次谐波有效值
    TO_STR(UC_HV_H17),        // C相电压17次谐波有效值
    TO_STR(UC_HV_H18),        // C相电压18次谐波有效值
    TO_STR(UC_HV_H19),        // C相电压19次谐波有效值
    TO_STR(UC_HV_H20),        // C相电压20次谐波有效值
    TO_STR(UC_HV_H21),        // C相电压21次谐波有效值
    TO_STR(UC_HV_H22),        // C相电压22次谐波有效值
    TO_STR(UC_HV_H23),        // C相电压23次谐波有效值
    TO_STR(UC_HV_H24),        // C相电压24次谐波有效值
    TO_STR(UC_HV_H25),        // C相电压25次谐波有效值
    TO_STR(UC_HV_H26),        // C相电压26次谐波有效值
    TO_STR(UC_HV_H27),        // C相电压27次谐波有效值
    TO_STR(UC_HV_H28),        // C相电压28次谐波有效值
    TO_STR(UC_HV_H29),        // C相电压29次谐波有效值
    TO_STR(UC_HV_H30),        // C相电压30次谐波有效值
    TO_STR(UC_HV_H31),        // C相电压31次谐波有效值   

    TO_STR(Ia_HV_H02),        // A相电流02次谐波有效值
    TO_STR(Ia_HV_H03),        // A相电流03次谐波有效值
    TO_STR(Ia_HV_H04),        // A相电流04次谐波有效值
    TO_STR(Ia_HV_H05),        // A相电流05次谐波有效值
    TO_STR(Ia_HV_H06),        // A相电流06次谐波有效值
    TO_STR(Ia_HV_H07),        // A相电流07次谐波有效值
    TO_STR(Ia_HV_H08),        // A相电流08次谐波有效值
    TO_STR(Ia_HV_H09),        // A相电流09次谐波有效值
    TO_STR(Ia_HV_H10),        // A相电流10次谐波有效值
    TO_STR(Ia_HV_H11),        // A相电流11次谐波有效值
    TO_STR(Ia_HV_H12),        // A相电流12次谐波有效值
    TO_STR(Ia_HV_H13),        // A相电流13次谐波有效值
    TO_STR(Ia_HV_H14),        // A相电流14次谐波有效值
    TO_STR(Ia_HV_H15),        // A相电流15次谐波有效值
    TO_STR(Ia_HV_H16),        // A相电流16次谐波有效值
    TO_STR(Ia_HV_H17),        // A相电流17次谐波有效值
    TO_STR(Ia_HV_H18),        // A相电流18次谐波有效值
    TO_STR(Ia_HV_H19),        // A相电流19次谐波有效值
    TO_STR(Ia_HV_H20),        // A相电流20次谐波有效值
    TO_STR(Ia_HV_H21),        // A相电流21次谐波有效值
    TO_STR(Ia_HV_H22),        // A相电流22次谐波有效值
    TO_STR(Ia_HV_H23),        // A相电流23次谐波有效值
    TO_STR(Ia_HV_H24),        // A相电流24次谐波有效值
    TO_STR(Ia_HV_H25),        // A相电流25次谐波有效值
    TO_STR(Ia_HV_H26),        // A相电流26次谐波有效值
    TO_STR(Ia_HV_H27),        // A相电流27次谐波有效值
    TO_STR(Ia_HV_H28),        // A相电流28次谐波有效值
    TO_STR(Ia_HV_H29),        // A相电流29次谐波有效值
    TO_STR(Ia_HV_H30),        // A相电流30次谐波有效值
    TO_STR(Ia_HV_H31),        // A相电流31次谐波有效值

    TO_STR(Ib_HV_H02),        // B相电流02次谐波有效值
    TO_STR(Ib_HV_H03),        // B相电流03次谐波有效值
    TO_STR(Ib_HV_H04),        // B相电流04次谐波有效值
    TO_STR(Ib_HV_H05),        // B相电流05次谐波有效值
    TO_STR(Ib_HV_H06),        // B相电流06次谐波有效值
    TO_STR(Ib_HV_H07),        // B相电流07次谐波有效值
    TO_STR(Ib_HV_H08),        // B相电流08次谐波有效值
    TO_STR(Ib_HV_H09),        // B相电流09次谐波有效值
    TO_STR(Ib_HV_H10),        // B相电流10次谐波有效值
    TO_STR(Ib_HV_H11),        // B相电流11次谐波有效值
    TO_STR(Ib_HV_H12),        // B相电流12次谐波有效值
    TO_STR(Ib_HV_H13),        // B相电流13次谐波有效值
    TO_STR(Ib_HV_H14),        // B相电流14次谐波有效值
    TO_STR(Ib_HV_H15),        // B相电流15次谐波有效值
    TO_STR(Ib_HV_H16),        // B相电流16次谐波有效值
    TO_STR(Ib_HV_H17),        // B相电流17次谐波有效值
    TO_STR(Ib_HV_H18),        // B相电流18次谐波有效值
    TO_STR(Ib_HV_H19),        // B相电流19次谐波有效值
    TO_STR(Ib_HV_H20),        // B相电流20次谐波有效值
    TO_STR(Ib_HV_H21),        // B相电流21次谐波有效值
    TO_STR(Ib_HV_H22),        // B相电流22次谐波有效值
    TO_STR(Ib_HV_H23),        // B相电流23次谐波有效值
    TO_STR(Ib_HV_H24),        // B相电流24次谐波有效值
    TO_STR(Ib_HV_H25),        // B相电流25次谐波有效值
    TO_STR(Ib_HV_H26),        // B相电流26次谐波有效值
    TO_STR(Ib_HV_H27),        // B相电流27次谐波有效值
    TO_STR(Ib_HV_H28),        // B相电流28次谐波有效值
    TO_STR(Ib_HV_H29),        // B相电流29次谐波有效值
    TO_STR(Ib_HV_H30),        // B相电流30次谐波有效值
    TO_STR(Ib_HV_H31),        // B相电流31次谐波有效值

    TO_STR(IC_HV_H02),        // C相电流02次谐波有效值
    TO_STR(IC_HV_H03),        // C相电流03次谐波有效值
    TO_STR(IC_HV_H04),        // C相电流04次谐波有效值
    TO_STR(IC_HV_H05),        // C相电流05次谐波有效值
    TO_STR(IC_HV_H06),        // C相电流06次谐波有效值
    TO_STR(IC_HV_H07),        // C相电流07次谐波有效值
    TO_STR(IC_HV_H08),        // C相电流08次谐波有效值
    TO_STR(IC_HV_H09),        // C相电流09次谐波有效值
    TO_STR(IC_HV_H10),        // C相电流10次谐波有效值
    TO_STR(IC_HV_H11),        // C相电流11次谐波有效值
    TO_STR(IC_HV_H12),        // C相电流12次谐波有效值
    TO_STR(IC_HV_H13),        // C相电流13次谐波有效值
    TO_STR(IC_HV_H14),        // C相电流14次谐波有效值
    TO_STR(IC_HV_H15),        // C相电流15次谐波有效值
    TO_STR(IC_HV_H16),        // C相电流16次谐波有效值
    TO_STR(IC_HV_H17),        // C相电流17次谐波有效值
    TO_STR(IC_HV_H18),        // C相电流18次谐波有效值
    TO_STR(IC_HV_H19),        // C相电流19次谐波有效值
    TO_STR(IC_HV_H20),        // C相电流20次谐波有效值
    TO_STR(IC_HV_H21),        // C相电流21次谐波有效值
    TO_STR(IC_HV_H22),        // C相电流22次谐波有效值
    TO_STR(IC_HV_H23),        // C相电流23次谐波有效值
    TO_STR(IC_HV_H24),        // C相电流24次谐波有效值
    TO_STR(IC_HV_H25),        // C相电流25次谐波有效值
    TO_STR(IC_HV_H26),        // C相电流26次谐波有效值
    TO_STR(IC_HV_H27),        // C相电流27次谐波有效值
    TO_STR(IC_HV_H28),        // C相电流28次谐波有效值
    TO_STR(IC_HV_H29),        // C相电流29次谐波有效值
    TO_STR(IC_HV_H30),        // C相电流30次谐波有效值
    TO_STR(IC_HV_H31),        // C相电流31次谐波有效值   

    TO_STR(Ua_THD),        // A相电压总畸变率
    TO_STR(Ub_THD),        // B相电压总畸变率
    TO_STR(Uc_THD),        // C相电压总畸变率
    TO_STR(Ia_THD),        // A相电流总畸变率
    TO_STR(Ib_THD),        // B相电流总畸变率
    TO_STR(Ic_THD),        // C相电流总畸变率

    TO_STR(Ua_OTHD),        // A相电压奇次谐波畸变率
    TO_STR(Ub_OTHD),        // B相电压奇次谐波畸变率
    TO_STR(Uc_OTHD),        // C相电压奇次谐波畸变率
    TO_STR(Ia_OTHD),        // A相电流奇次谐波畸变率
    TO_STR(Ib_OTHD),        // B相电流奇次谐波畸变率
    TO_STR(Ic_OTHD),        // C相电流奇次谐波畸变率

    TO_STR(Ua_ETHD),        // A相电压偶次谐波畸变率
    TO_STR(Ub_ETHD),        // B相电压偶次谐波畸变率
    TO_STR(Uc_ETHD),        // C相电压偶次谐波畸变率
    TO_STR(Ia_ETHD),        // A相电流偶次谐波畸变率
    TO_STR(Ib_ETHD),        // B相电流偶次谐波畸变率
    TO_STR(Ic_ETHD),        // C相电流偶次谐波畸变率

    TO_STR(K_Factor_A),        // A相电流K因子
    TO_STR(K_Factor_B),        // B相电流K因子
    TO_STR(K_Factor_C),        // C相电流K因子



    TO_STR(KI01_STA),        // 开入01状态
    TO_STR(KI02_STA),        // 开入02状态
    TO_STR(KI03_STA),        // 开入03状态
    TO_STR(KI04_STA),        // 开入04状态
    TO_STR(KI05_STA),        // 开入05状态
    TO_STR(KI06_STA),        // 开入06状态
    TO_STR(KI07_STA),        // 开入07状态
    TO_STR(KI08_STA),        // 开入08状态
    TO_STR(KI09_STA),        // 开入09状态
    TO_STR(KI10_STA),        // 开入10状态   

    TO_STR(KO01_STA),        // 开出01状态
    TO_STR(KO02_STA),        // 开出02状态
    TO_STR(KO03_STA),        // 开出03状态
    TO_STR(KO04_STA),        // 开出04状态
    TO_STR(KO05_STA),        // 开出05状态
    TO_STR(KO06_STA),        // 开出06状态
    TO_STR(KO07_STA),        // 开出07状态
    TO_STR(KO08_STA),        // 开出08状态
    TO_STR(KO09_STA),        // 开出09状态
    TO_STR(KO10_STA),        // 开出10状态         


};

char *share_memory_down_cfg[SHARE_MEMORY_DOWN_SIZE] = {
    TO_STR(Timestamp),        // 时间戳

    TO_STR(INV_PWR_CTRL01),        // 逆变器功率控制01
    TO_STR(INV_PWR_CTRL02),        // 逆变器功率控制02
    TO_STR(INV_PWR_CTRL03),        // 逆变器功率控制03
    TO_STR(INV_PWR_CTRL04),        // 逆变器功率控制04
    TO_STR(INV_PWR_CTRL05),        // 逆变器功率控制05
    TO_STR(INV_PWR_CTRL06),        // 逆变器功率控制06
    TO_STR(INV_PWR_CTRL07),        // 逆变器功率控制07
    TO_STR(INV_PWR_CTRL08),        // 逆变器功率控制08
    TO_STR(INV_PWR_CTRL09),        // 逆变器功率控制09
    TO_STR(INV_PWR_CTRL10),        // 逆变器功率控制10
    TO_STR(INV_PWR_CTRL11),        // 逆变器功率控制11
    TO_STR(INV_PWR_CTRL12),        // 逆变器功率控制12

    TO_STR(CTRL_POINT01),        // 控制点01
    TO_STR(CTRL_POINT02),        // 控制点02
    TO_STR(CTRL_POINT03),        // 控制点03
    TO_STR(CTRL_POINT04),        // 控制点04
    TO_STR(CTRL_POINT05),        // 控制点05
    TO_STR(CTRL_POINT06),        // 控制点06
    TO_STR(CTRL_POINT07),        // 控制点07
    TO_STR(CTRL_POINT08),        // 控制点08
    TO_STR(CTRL_POINT09),        // 控制点09
    TO_STR(CTRL_POINT10),        // 控制点10

    TO_STR(INV_U1A),        // 逆变器U1A
    TO_STR(INV_U1B),        // 逆变器U1A
    TO_STR(INV_U1C),        // 逆变器U1B
    TO_STR(INV_I1A),        // 逆变器U1C
    TO_STR(INV_I1B),        // 逆变器I1A
    TO_STR(INV_I1C),        // 逆变器I1B
    TO_STR(INV_U2A),        // 逆变器U2A
    TO_STR(INV_U2B),        // 逆变器U2A
    TO_STR(INV_U2C),        // 逆变器U2B
    TO_STR(INV_I2A),        // 逆变器U2C
    TO_STR(INV_I2B),        // 逆变器I2A
    TO_STR(INV_I2C),        // 逆变器I2B
    TO_STR(INV_U3A),        // 逆变器U3A
    TO_STR(INV_U3B),        // 逆变器U3A
    TO_STR(INV_U3C),        // 逆变器U3B
    TO_STR(INV_I3A),        // 逆变器U3C
    TO_STR(INV_I3B),        // 逆变器I3A
    TO_STR(INV_I3C),        // 逆变器I3B
    TO_STR(INV_U4A),        // 逆变器U4A
    TO_STR(INV_U4B),        // 逆变器U4A
    TO_STR(INV_U4C),        // 逆变器U4B
    TO_STR(INV_I4A),        // 逆变器U4C
    TO_STR(INV_I4B),        // 逆变器I4A
    TO_STR(INV_I4C),        // 逆变器I4B

    TO_STR(KO01_SET),       // 开出01控制
    TO_STR(KO02_SET),       // 开出02控制
    TO_STR(KO03_SET),       // 开出03控制
    TO_STR(KO04_SET),       // 开出04控制
    TO_STR(KO05_SET),       // 开出05控制
    TO_STR(KO06_SET),       // 开出06控制
    TO_STR(KO07_SET),       // 开出07控制
    TO_STR(KO08_SET),       // 开出08控制
    TO_STR(KO09_SET),       // 开出09控制
    TO_STR(KO10_SET),       // 开出10控制

    TO_STR(Cali_Set),       // 校准设置

};


void share_memory_up_model_init(void)
{
    unsigned short idx = 0;
    for(int i = 0; i < SHARE_MEMORY_UP_SIZE; i++)
    {
        idx = getMeasure8100Index(share_memory_cfg[i]);
        if(idx == 0xFFFF)
        {
            rt_kprintf("share_memory_up_model_init error: [%d]%s not found in measure8100\n", i, share_memory_cfg[i]);
            Send_Event_To_Cache(ETP_SHM_MODEL_NO, EVT_SET, RT_NULL);
        }
        else
        {
            if(idx != i){
                rt_kprintf("share_memory_up_model_init error: [%d]%s in .xml. [%d]%s in rt-thread \n", idx, share_memory_cfg[i], i, share_memory_cfg[i]);
                Send_Event_To_Cache(ETP_SHM_MODEL_ERROR, EVT_SET, RT_NULL);
            }
            shm_up_cfg[i].shm_idx = idx;
        }
    }
    rt_kprintf("share_memory_up_model_init done\n");
}

void share_memory_down_model_init(void)
{
    unsigned short idx = 0;
    for(int i = 0; i < SHARE_MEMORY_DOWN_SIZE; i++)
    {
        idx = getMeasure860Index(share_memory_down_cfg[i]);
        if(idx == 0xFFFF)
        {
            rt_kprintf("share_memory_down_model_init error: [%d]%s not found in measure860\n", i, share_memory_down_cfg[i]);
            Send_Event_To_Cache(ETP_SHM_MODEL_NO, EVT_SET, RT_NULL);
        }
        else
        {
            if(idx != i){
                rt_kprintf("share_memory_down_model_init error: [%d]%s in .xml. [%d]%s in rt-thread \n", idx, share_memory_down_cfg[i], i, share_memory_down_cfg[i]);
                Send_Event_To_Cache(ETP_SHM_MODEL_ERROR, EVT_SET, RT_NULL);
            }
            shm_down_cfg[i].shm_idx = idx;
        }
    }
}


void share_memory_model_init(void)
{
    share_memory_up_model_init();
    share_memory_down_model_init();
}

