#include "app_entry.h"

void app_entry(void)
{
    /* TODO: 初始化各业务状态机与 BSP 抽象绑定，随后进入主调度循环或启动 RTOS 调度器 */
    for (;;) {
        /* 裸机前后台模式下在此运行非阻塞周期任务；RTOS 模式下若由 main 启动调度器则按架构调整 */
    }
}
