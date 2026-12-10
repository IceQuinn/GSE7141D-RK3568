#include "ctu_cfg.h"
#include "eep_mgmt.h"
#include "AB_check.h"
#include "event_deal.h"
#include "sys.h"
#include "relay_cfg.h"
#include "share_memory.h"

#define DBG_SECTION_NAME "ctu_cfg"
#define DBG_LEVEL DBG_LOG
#include <rtdbg.h>


GSE8625_CfgTypeDef_Vlast ctu_cfg;

void set_default_para(void)
{
    // /* 通讯参数 */
    // ctu_cfg.uart_protocol[UART_1]     = 0;        //协议,0=modbus协议,1=dlt645协议
    // ctu_cfg.uart_baud[UART_1]         = 9600;     //波特率
    // ctu_cfg.uart_check[UART_1]        = 0;        //校验位

    // ctu_cfg.uart_protocol[UART_3]     = 0;        //协议,0=modbus协议,1=dlt645协议
    // ctu_cfg.uart_baud[UART_3]         = 9600;     //波特率
    // ctu_cfg.uart_check[UART_3]        = 0;        //校验位

    // ctu_cfg.uart_protocol[UART_6]     = 0;        //协议,0=modbus协议,1=dlt645协议
    // ctu_cfg.uart_baud[UART_6]         = 9600;     //波特率
    // ctu_cfg.uart_check[UART_6]        = 0;        //校验位

    // ctu_cfg.modbus_slave_addr           = 1;        //从机地址
    // for(uint8_t i=0; i<6; i++)
    // {
    //     ctu_cfg.dlt645_bcd_addr[i]      = i;        //dlt645通信地址
    // }
    /* 基本参数 */
    ctu_cfg.show_ctrl                   = 1;        //显示配置 1：显一次值，2：显示二次值
    /* IO参数 */
    for(uint8_t i=0; i<KI_MAX; i++)
    {
        ctu_cfg.DI_delay[i]             = 20;       //DI去抖时间    20ms
    }
    for(uint8_t i=0; i<KO_MAX; i++)
    {
        ctu_cfg.DO_delay[i]             = 500;       //KO脉冲延时    500ms
    }
    // /* 显示参数 */
    // ctu_cfg.backlight_time              = 1;        //背光时间分钟
    // ctu_cfg.backlight_Rate              = 50;       //背光亮度
    // //GSE8625-QR/GSE8625-DG-B
    // ctu_cfg.constrast                   = 90;       //对比度
    // /* 装置维护 */
    // ctu_cfg.user_password               = 1111;     //用户密码
    // ctu_cfg.admin_password              = 8000;     //厂商密码
    // ctu_cfg.button_func                 = 0;        //按键模式
    // ctu_cfg.iwdg_timeout                = 10;       //独立看门狗超时时间，默认10s
    // ctu_cfg.power_ctrl                  = 1;        //电源中断控制，1：开启，0：关闭
    // ctu_cfg.n_topo         = 0;        //不使能N相拓扑识别功能

    // /* 150:1互感器实测参数 */
    // ctu_cfg.trig_setting_hi             = 2500;    //特征识别门槛上限
    // ctu_cfg.trig_setting_low            = 1600;    //特征识别门槛下限
    // ctu_cfg.trig_cycle_dc_setting       = 1500;     //周波直流门槛值
    // ctu_cfg.trig_sample_setting         = 200;      //采样值突变量门槛值
    // ctu_cfg.n_trig_setting_hi           = 18000;    //N相特征识别门槛上限
    // ctu_cfg.n_trig_setting_low          = 10000;    //N相特征识别门槛下限
    // ctu_cfg.n_trig_cycle_dc_setting     = 8000;     //N相周波直流门槛值
    // ctu_cfg.n_trig_sample_setting       = 300;      //N相采样值突变量门槛值
    // ctu_cfg.trig_confirm_num            = 7;        //特征识别次数
    // ctu_cfg.topo_timeout                = 10;       //拓扑识别超时时间，默认时间5min
    // ctu_cfg.topo_pxy_setting            = 850;      //相关系数门槛值
    // ctu_cfg.topo_filter_threshold       = 1600;     //欧式距离门槛值上限
    // ctu_cfg.topo_mutation_threshold     = 2080;     //欧式距离门槛值上限          = 1600;

    // /* 无线配置 */
    // ctu_cfg.wl_channel                  = 60;       //默认470MHz
    // ctu_cfg.wl_addr                     = 0x0001;   //无线地址

    for(uint8_t i=0; i<KO_MAX; i++)
    {
        ctu_cfg.yk_do_delay[i] = 10000; // 手动开出保持时间    10s
    }

    // sample_vol_resistor = 49.9;                 //电压通道采样电阻
    // sample_cur_resistor = 3.75;                 //电流通道采样电阻
}

void set_default_data(void)
{
    Send_Event_To_Cache(ETP_RES_DEFAULT_PARA, EVT_SET, RT_NULL);
    set_default_para();
    ctu_cfg_save();
    check_save_sta.check_para_sta = 0;
}
MSH_CMD_EXPORT(set_default_data, set_default_data);

void ctu_cfg_save(void)
{
    if(is_power_down() && !is_power_down_legal_work()){
        LOG_E("Power Down ctu_cfg_save Quit");
        return ;
    }

    AB_save(write_eeprom, EEP_CTU_ADDR_A, EEP_CTU_ADDR_B, &ctu_cfg, CTU_CFG_VER, sizeof(ctu_cfg), "EEPROM CTU CFG");
}
MSH_CMD_EXPORT(ctu_cfg_save, ctu_cfg_save);


void ctu_cfg_show(void)
{
    rt_kprintf("show_ctrl: %d\n", ctu_cfg.show_ctrl);
    for(uint8_t i=0; i<KI_MAX; i++)
    {
        rt_kprintf("DI_delay[%d]: %d\n", i, ctu_cfg.DI_delay[i]);
    }
    for(uint8_t i=0; i<KO_MAX; i++)
    {
        rt_kprintf("DO_delay[%d]: %d\n", i, ctu_cfg.DO_delay[i]);
    }
    for(uint8_t i=0; i<KO_MAX; i++)
    {
        rt_kprintf("yk_do_delay[%d]: %d\n", i, ctu_cfg.yk_do_delay[i]);
    }

    rt_kprintf("relay_cfg.func_overload: %d\n", relay_cfg.func_overload);
    rt_kprintf("relay_cfg.func_short_circuit: %d\n", relay_cfg.func_short_circuit);
    rt_kprintf("relay_cfg.func_quick_break_current: %d\n", relay_cfg.func_quick_break_current);
    rt_kprintf("relay_cfg.func_limit_time_quickbreak_current: %d\n", relay_cfg.func_limit_time_quickbreak_current);
    rt_kprintf("relay_cfg.func_over_current: %d\n", relay_cfg.func_over_current);
    rt_kprintf("relay_cfg.func_3I0: %d\n", relay_cfg.func_3I0);
    rt_kprintf("relay_cfg.func_open_phase: %d\n", relay_cfg.func_open_phase);
    rt_kprintf("relay_cfg.func_u_order: %d\n", relay_cfg.func_u_order);
    rt_kprintf("relay_cfg.func_i_order: %d\n", relay_cfg.func_i_order);
    rt_kprintf("relay_cfg.func_phase_break: %d\n", relay_cfg.func_phase_break);
    rt_kprintf("relay_cfg.func_residual_current: %d\n", relay_cfg.func_residual_current);
    rt_kprintf("relay_cfg.func_over_voltage: %d\n", relay_cfg.func_over_voltage);
    rt_kprintf("relay_cfg.func_under_voltage: %d\n", relay_cfg.func_under_voltage);
    rt_kprintf("relay_cfg.func_lost_phase: %d\n", relay_cfg.func_lost_phase);
    rt_kprintf("relay_cfg.func_high_frequence: %d\n", relay_cfg.func_high_frequence);
    rt_kprintf("relay_cfg.func_low_frequence: %d\n", relay_cfg.func_low_frequence);

    rt_kprintf("relay_cfg.overload_setting: %d\n", relay_cfg.overload_setting);
    rt_kprintf("relay_cfg.overload_t_delay: %d\n", relay_cfg.overload_t_delay);
    rt_kprintf("relay_cfg.overload_ko_idx: %d\n", relay_cfg.overload_ko_idx);

    rt_kprintf("relay_cfg.short_circuit_setting: %d\n", relay_cfg.short_circuit_setting);
    rt_kprintf("relay_cfg.short_circuit_t_delay: %d\n", relay_cfg.short_circuit_tdelay);
    rt_kprintf("relay_cfg.short_circuit_ko_idx: %d\n", relay_cfg.short_circuit_ko_idx);

    rt_kprintf("relay_cfg.quick_break_current_setting: %d\n", relay_cfg.quickbreak_current_setting);
    rt_kprintf("relay_cfg.quick_break_current_t_delay: %d\n", relay_cfg.quickbreak_current_t_delay);
    rt_kprintf("relay_cfg.quick_break_current_ko_idx: %d\n", relay_cfg.quickbreak_current_ko_idx);

    rt_kprintf("relay_cfg.limit_t_quickbreak_current_setting: %d\n", relay_cfg.limit_t_quickbreak_current_setting);
    rt_kprintf("relay_cfg.limit_t_quickbreak_current_t_delay: %d\n", relay_cfg.limit_t_quickbreak_current_t_delay);
    rt_kprintf("relay_cfg.limit_t_quickbreak_current_ko_idx: %d\n", relay_cfg.limit_t_quickbreak_current_ko_idx);

    rt_kprintf("relay_cfg.overcurrent_setting: %d\n", relay_cfg.overcurrent_setting);
    rt_kprintf("relay_cfg.overcurrent_t_delay: %d\n", relay_cfg.overcurrent_t_delay);
    rt_kprintf("relay_cfg.overcurrent_ko_idx: %d\n", relay_cfg.overcurrent_ko_idx);

    rt_kprintf("relay_cfg._3I0_setting: %d\n", relay_cfg._3I0_setting);
    rt_kprintf("relay_cfg._3I0_t_delay: %d\n", relay_cfg._3I0_t_delay);
    rt_kprintf("relay_cfg._3I0_ko_idx: %d\n", relay_cfg._3I0_ko_idx);

    rt_kprintf("relay_cfg.openphase_setting_h: %d\n", relay_cfg.openphase_setting_h);
    rt_kprintf("relay_cfg.openphase_setting_l: %d\n", relay_cfg.openphase_setting_l);
    rt_kprintf("relay_cfg.openphase_t_delay: %d\n", relay_cfg.openphase_tdelay);
    rt_kprintf("relay_cfg.openphase_ko_idx: %d\n", relay_cfg.openphase_ko_idx);

    rt_kprintf("relay_cfg.phase_u_order_t_delay: %d\n", relay_cfg.phase_u_order_tdelay);
    rt_kprintf("relay_cfg.phase_u_order_ko_idx: %d\n", relay_cfg.phase_u_order_ko_idx);

    rt_kprintf("relay_cfg.phase_i_order_t_delay: %d\n", relay_cfg.phase_i_order_tdelay);
    rt_kprintf("relay_cfg.phase_i_order_ko_idx: %d\n", relay_cfg.phase_i_order_ko_idx);

    rt_kprintf("relay_cfg.phase_break_t_delay: %d\n", relay_cfg.phase_break_tdelay);
    rt_kprintf("relay_cfg.phase_break_ko_idx: %d\n", relay_cfg.phase_break_ko_idx);

    rt_kprintf("relay_cfg.residual_current_setting: %d\n", relay_cfg.residual_current_setting);
    rt_kprintf("relay_cfg.residual_current_t_delay: %d\n", relay_cfg.residual_current_t_delay);
    rt_kprintf("relay_cfg.residual_current_ko_idx: %d\n", relay_cfg.residual_current_ko_idx);

    rt_kprintf("relay_cfg.over_voltage_setting: %d\n", relay_cfg.overvoltage_setting);
    rt_kprintf("relay_cfg.over_voltage_t_delay: %d\n", relay_cfg.overvoltage_t_delay);
    rt_kprintf("relay_cfg.over_voltage_ko_idx: %d\n", relay_cfg.overvoltage_ko_idx);

    rt_kprintf("relay_cfg.under_voltage_setting: %d\n", relay_cfg.undervoltage_setting);
    rt_kprintf("relay_cfg.under_voltage_t_delay: %d\n", relay_cfg.undervoltage_t_delay);
    rt_kprintf("relay_cfg.under_voltage_ko_idx: %d\n", relay_cfg.undervoltage_ko_idx);

    rt_kprintf("relay_cfg.lost_phase_setting: %d\n", relay_cfg.lostphase_setting);
    rt_kprintf("relay_cfg.lost_phase_t_delay: %d\n", relay_cfg.lostphase_tdelay);
    rt_kprintf("relay_cfg.lost_phase_ko_idx: %d\n", relay_cfg.lostphase_ko_idx);

    rt_kprintf("relay_cfg.high_frequence_setting: %d\n", relay_cfg.high_frequence_setting);
    rt_kprintf("relay_cfg.high_frequence_t_delay: %d\n", relay_cfg.high_frequence_tdelay);
    rt_kprintf("relay_cfg.high_frequence_ko_idx: %d\n", relay_cfg.high_frequence_ko_idx);

    rt_kprintf("relay_cfg.low_frequence_setting: %d\n", relay_cfg.low_frequence_setting);
    rt_kprintf("relay_cfg.low_frequence_t_delay: %d\n", relay_cfg.low_frequence_tdelay);
    rt_kprintf("relay_cfg.low_frequence_ko_idx: %d\n", relay_cfg.low_frequence_ko_idx);


    rt_kprintf("relay_cfg.ct_primary_side: %d\n", relay_cfg.ct_primary_side);
    rt_kprintf("relay_cfg.ct_secondary_side: %d\n", relay_cfg.ct_secondary_side);
    rt_kprintf("relay_cfg.Inc_ct_pri: %d\n", relay_cfg.Inc_ct_pri);
    rt_kprintf("relay_cfg.Inc_ct_sec: %d\n", relay_cfg.Inc_ct_sec);
}
MSH_CMD_EXPORT(ctu_cfg_show, ctu_cfg_show);

void ctu_cfg_check(void)
{
    if(0 == get_8600_data_frame()->shm_init_set_flg){
        return ;
    }
    
    tdsSetRamCalc *setting_Ptr = shm_get_setting1_ptr();
    ctu_cfg.show_ctrl = setting_Ptr[CTU_CFG_SHOW_CTRL_].tSetAct.dwVal;
    ctu_cfg.DI_delay[KI_1] = setting_Ptr[CTU_CFG_DI_DELAY_1].tSetAct.dwVal;
    ctu_cfg.DI_delay[KI_2] = setting_Ptr[CTU_CFG_DI_DELAY_2].tSetAct.dwVal;
    ctu_cfg.DI_delay[KI_3] = setting_Ptr[CTU_CFG_DI_DELAY_3].tSetAct.dwVal;
    ctu_cfg.DI_delay[KI_4] = setting_Ptr[CTU_CFG_DI_DELAY_4].tSetAct.dwVal;

    ctu_cfg.DO_delay[KO_1] = setting_Ptr[CTU_CFG_DO_DELAY_1].tSetAct.dwVal;
    ctu_cfg.DO_delay[KO_2] = setting_Ptr[CTU_CFG_DO_DELAY_2].tSetAct.dwVal;

    ctu_cfg.yk_do_delay[KO_1] = setting_Ptr[CTU_CFG_YK_DO_DELAY_1].tSetAct.dwVal;
    ctu_cfg.yk_do_delay[KO_2] = setting_Ptr[CTU_CFG_YK_DO_DELAY_2].tSetAct.dwVal;

    relay_cfg.func_overload             = setting_Ptr[RELAY_FUNC_OVERLOAD].tSetAct.dwVal;         // 过载保护-功能投退
    relay_cfg.func_short_circuit        = setting_Ptr[RELAY_FUNC_SHORT_CIRCUIT].tSetAct.dwVal;    // 短路保护-功能投退
    relay_cfg.func_quick_break_current  = setting_Ptr[RELAY_FUNC_QUICK_BREAK_CURRENT].tSetAct.dwVal;  // 速断电流保护-功能投退
    relay_cfg.func_limit_time_quickbreak_current = setting_Ptr[RELAY_FUNC_LIMIT_TIME_QUICKBREAK_CURRENT].tSetAct.dwVal;   // 限时速断电流保护-动作定值
    relay_cfg.func_over_current         = setting_Ptr[RELAY_FUNC_OVER_CURRENT].tSetAct.dwVal;         // 过电流保护-功能投退
    relay_cfg.func_3I0                  = setting_Ptr[RELAY_FUNC_3I0].tSetAct.dwVal;                  // 零序过流保护-功能投退
    relay_cfg.func_open_phase           = setting_Ptr[RELAY_FUNC_OPEN_PHASE].tSetAct.dwVal;           // 缺相检测-功能投退
    relay_cfg.func_u_order              = setting_Ptr[RELAY_FUNC_U_ORDER].tSetAct.dwVal;              // 电压相序保护-功能投退
    relay_cfg.func_i_order              = setting_Ptr[RELAY_FUNC_I_ORDER].tSetAct.dwVal;              // 电流相序保护-功能投退
    relay_cfg.func_phase_break          = setting_Ptr[RELAY_FUNC_PHASE_BREAK].tSetAct.dwVal;          // 断零检测-功能投退
    relay_cfg.func_residual_current     = setting_Ptr[RELAY_FUNC_RESIDUAL_CURRENT].tSetAct.dwVal;     // 接地检测-功能投退
    relay_cfg.func_over_voltage         = setting_Ptr[RELAY_FUNC_OVER_VOLTAGE].tSetAct.dwVal;         // 过压保护-功能投退
    relay_cfg.func_under_voltage        = setting_Ptr[RELAY_FUNC_UNDER_VOLTAGE].tSetAct.dwVal;        // 欠压保护-功能投退
    relay_cfg.func_lost_phase           = setting_Ptr[RELAY_FUNC_LOST_PHASE].tSetAct.dwVal;           // 全失压检测-功能投退
    relay_cfg.func_high_frequence       = setting_Ptr[RELAY_FUNC_HIGH_FREQUENCE].tSetAct.dwVal;       // 频率越上限-功能投退
    relay_cfg.func_low_frequence        = setting_Ptr[RELAY_FUNC_LOW_FREQUENCE].tSetAct.dwVal;        // 频率越下限-功能投退
    // relay_cfg.func_temp[] = setting_Ptr[RELAY_FUNC_TEMP_CHAN_1];
    // relay_cfg.func_temp_chan_2 = setting_Ptr[RELAY_FUNC_TEMP_CHAN_2];
    // relay_cfg.func_temp_chan_3 = setting_Ptr[RELAY_FUNC_TEMP_CHAN_3];

    relay_cfg.overload_setting         = setting_Ptr[RELAY_OVERLOAD_SETTING].tSetAct.dwVal;       // 过载保护-动作定值
    relay_cfg.overload_t_delay         = setting_Ptr[RELAY_OVERLOAD_TDELAY].tSetAct.dwVal;       // 过载保护-时间定值
    relay_cfg.overload_ko_idx          = setting_Ptr[RELAY_OVERLOAD_KO_IDX].tSetAct.dwVal;       // 过载保护-动作出口

    relay_cfg.short_circuit_setting    = setting_Ptr[RELAY_SHORT_CIRCUIT_SETTING].tSetAct.dwVal;    // 短路保护-动作定值
    relay_cfg.short_circuit_tdelay     = setting_Ptr[RELAY_SHORT_CIRCUIT_TDELAY].tSetAct.dwVal;    // 短路保护-时间定值
    relay_cfg.short_circuit_ko_idx     = setting_Ptr[RELAY_SHORT_CIRCUIT_KO_IDX].tSetAct.dwVal;    // 短路保护-动作出口

    relay_cfg.quickbreak_current_setting = setting_Ptr[RELAY_QUICKBREAK_CURRENT_SETTING].tSetAct.dwVal; // 速断电流保护-动作定值
    relay_cfg.quickbreak_current_t_delay = setting_Ptr[RELAY_QUICKBREAK_CURRENT_TDELAY].tSetAct.dwVal; // 速断电流保护-时间定值
    relay_cfg.quickbreak_current_ko_idx = setting_Ptr[RELAY_QUICKBREAK_CURRENT_KO_IDX].tSetAct.dwVal; // 速断电流保护-动作出口

    relay_cfg.limit_t_quickbreak_current_setting = setting_Ptr[RELAY_LIMIT_T_QUICKBREAK_CURRENT_SETTING].tSetAct.dwVal; // 限时速断电流保护-动作定值
    relay_cfg.limit_t_quickbreak_current_t_delay = setting_Ptr[RELAY_LIMIT_T_QUICKBREAK_CURRENT_TDELAY].tSetAct.dwVal; // 限时速断电流保护-时间定值
    relay_cfg.limit_t_quickbreak_current_ko_idx = setting_Ptr[RELAY_LIMIT_T_QUICKBREAK_CURRENT_KO_IDX].tSetAct.dwVal; // 限时速断电流保护-动作出口

    relay_cfg.overcurrent_setting     = setting_Ptr[RELAY_OVER_CURRENT_SETTING].tSetAct.dwVal;     // 过电流保护-动作定值
    relay_cfg.overcurrent_t_delay     = setting_Ptr[RELAY_OVER_CURRENT_TDELAY].tSetAct.dwVal;     // 过电流保护-时间定值
    relay_cfg.overcurrent_ko_idx      = setting_Ptr[RELAY_OVER_CURRENT_KO_IDX].tSetAct.dwVal;      // 过电流保护-动作出口

    relay_cfg._3I0_setting            = setting_Ptr[RELAY_3I0_SETTING].tSetAct.dwVal;            // 零序过流保护-动作定值
    relay_cfg._3I0_t_delay            = setting_Ptr[RELAY_3I0_TDELAY].tSetAct.dwVal;            // 零序过流保护-时间定值
    relay_cfg._3I0_ko_idx             = setting_Ptr[RELAY_3I0_KO_IDX].tSetAct.dwVal;             // 零序过流保护-动作出口

    relay_cfg.openphase_setting_h      = setting_Ptr[RELAY_OPEN_PHASE_SETTING_H].tSetAct.dwVal;      // 缺相检测-有压门槛值
    relay_cfg.openphase_setting_l      = setting_Ptr[RELAY_OPEN_PHASE_SETTING_L].tSetAct.dwVal;      // 缺相检测-无压门槛值
    relay_cfg.openphase_tdelay         = setting_Ptr[RELAY_OPEN_PHASE_TDELAY].tSetAct.dwVal;         // 缺相检测-时间定值
    relay_cfg.openphase_ko_idx         = setting_Ptr[RELAY_OPEN_PHASE_KO_IDX].tSetAct.dwVal;         // 缺相检测-动作出口

    relay_cfg.phase_u_order_tdelay     = setting_Ptr[RELAY_U_ORDER_TDELAY].tSetAct.dwVal;     // 电压相序检测-时间定值
    relay_cfg.phase_u_order_ko_idx     = setting_Ptr[RELAY_U_ORDER_KO_IDX].tSetAct.dwVal;     // 电压相序检测-动作出口

    relay_cfg.phase_i_order_tdelay     = setting_Ptr[RELAY_I_ORDER_TDELAY].tSetAct.dwVal;     // 电流相序检测-时间定值
    relay_cfg.phase_i_order_ko_idx     = setting_Ptr[RELAY_I_ORDER_KO_IDX].tSetAct.dwVal;     // 电流相序检测-动作出口

    relay_cfg.phase_break_tdelay       = setting_Ptr[RELAY_PHASE_BREAK_TDELAY].tSetAct.dwVal;       // 断零检测-时间定值
    relay_cfg.phase_break_ko_idx       = setting_Ptr[RELAY_PHASE_BREAK_KO_IDX].tSetAct.dwVal;       // 断零检测-动作出口

    relay_cfg.residual_current_setting = setting_Ptr[RELAY_RESIDUAL_CURRENT_SETTING].tSetAct.dwVal; // 接地检测-动作定值
    relay_cfg.residual_current_t_delay = setting_Ptr[RELAY_RESIDUAL_CURRENT_TDELAY].tSetAct.dwVal; // 接地检测-时间定值
    relay_cfg.residual_current_ko_idx  = setting_Ptr[RELAY_RESIDUAL_CURRENT_KO_IDX].tSetAct.dwVal; // 接地检测-动作出口

    relay_cfg.overvoltage_setting       = setting_Ptr[RELAY_OVER_VOLTAGE_SETTING].tSetAct.dwVal;       // 过压保护-动作定值
    relay_cfg.overvoltage_t_delay       = setting_Ptr[RELAY_OVER_VOLTAGE_TDELAY].tSetAct.dwVal;       // 过压保护-时间定值
    relay_cfg.overvoltage_ko_idx        = setting_Ptr[RELAY_OVER_VOLTAGE_KO_IDX].tSetAct.dwVal;       // 过压保护-动作出口

    relay_cfg.undervoltage_setting      = setting_Ptr[RELAY_UNDER_VOLTAGE_SETTING].tSetAct.dwVal;      // 欠压保护-动作定值
    relay_cfg.undervoltage_t_delay      = setting_Ptr[RELAY_UNDER_VOLTAGE_TDELAY].tSetAct.dwVal;      // 欠压保护-时间定值
    relay_cfg.undervoltage_ko_idx       = setting_Ptr[RELAY_UNDER_VOLTAGE_KO_IDX].tSetAct.dwVal;       // 欠压保护-动作出口

    relay_cfg.lostphase_setting         = setting_Ptr[RELAY_LOST_PHASE_SETTING].tSetAct.dwVal;        // 全失压检测-动作定值
    relay_cfg.lostphase_tdelay          = setting_Ptr[RELAY_LOST_PHASE_TDELAY].tSetAct.dwVal;        // 全失压检测-时间定值
    relay_cfg.lostphase_ko_idx          = setting_Ptr[RELAY_LOST_PHASE_KO_IDX].tSetAct.dwVal;         // 全失压检测-动作出口

    relay_cfg.high_frequence_setting    = setting_Ptr[RELAY_HIGH_FREQUENCE_SETTING].tSetAct.dwVal;   // 频率越上限-动作定值
    relay_cfg.high_frequence_tdelay     = setting_Ptr[RELAY_HIGH_FREQUENCE_TDELAY].tSetAct.dwVal;   // 频率越上限-时间定值
    relay_cfg.high_frequence_ko_idx     = setting_Ptr[RELAY_HIGH_FREQUENCE_KO_IDX].tSetAct.dwVal;    // 频率越上限-动作出口

    relay_cfg.low_frequence_setting     = setting_Ptr[RELAY_LOW_FREQUENCE_SETTING].tSetAct.dwVal;    // 频率越下限-动作定值
    relay_cfg.low_frequence_tdelay      = setting_Ptr[RELAY_LOW_FREQUENCE_TDELAY].tSetAct.dwVal;    // 频率越下限-时间定值
    relay_cfg.low_frequence_ko_idx      = setting_Ptr[RELAY_LOW_FREQUENCE_KO_IDX].tSetAct.dwVal;     // 频率越下限-动作出口

    relay_cfg.ct_primary_side           = setting_Ptr[RELAY_CT_1].tSetAct.dwVal;       // CT一次侧
    relay_cfg.ct_secondary_side         = setting_Ptr[RELAY_CT_2].tSetAct.dwVal;       // CT二次侧

    relay_cfg.Inc_ct_pri                = setting_Ptr[RELAY_INC_CT_1].tSetAct.dwVal;     // 剩余电流CT一次侧
    relay_cfg.Inc_ct_sec                = setting_Ptr[RELAY_INC_CT_2].tSetAct.dwVal;     // 剩余电流CT二次侧

    get_8600_data_frame()->shm_init_set_flg = 0;
    rt_kprintf("new cfg, read sharememory ok!\n");


    
//     int check_sta = 0;
//     check_sta = AB_check(read_eeprom,       //读接口
//                     write_eeprom,           //写接口
//                     EEP_CTU_ADDR_A,       //A区地址
//                     EEP_CTU_ADDR_B,       //B区地址
//                     &ctu_cfg,             //数据内存
//                     sizeof(ctu_cfg),      //数据大小
//                     "EEPROM CTU CFG");    //描述
//     if(1 == check_sta)
//     {
//         check_save_sta.check_para_sta = 1;
//         Send_Event_To_Cache(ETP_PARA_CHECK_ERROR, EVT_SET, RT_NULL);
//         set_default_data();
//     }
//     else
//     {
//         // 版本升级
// //        CFG_Vx_To_Vlast(ctu_cfg.hdr.ver, ctu_cfg.hdr.len);
// //        ctu_cfg_save();
//     }

}