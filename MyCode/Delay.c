#include "main.h"
#include "Delay.h"



/**
  * @brief  微秒级延时（基于SysTick VAL寄存器轮询）
  * @param  us: 延时时长，单位微秒
  * @note   延时期间不会关闭SysTick中断，但依赖HAL库已初始化SysTick
  */
void Delay_us(uint32_t us)
{
    uint32_t start = SysTick->VAL;
    uint32_t ticks = us * CPU_FREQUENCY_MHZ;  // 72MHz下，1us需要72个计数
    uint32_t elapsed = 0;
    uint32_t current;

    while (elapsed < ticks)
    {
        current = SysTick->VAL;
        if (current <= start)
        {
            // 未发生回绕（VAL递减）
            elapsed += start - current;
        }
        else
        {
            // 发生回绕：从start减到0，然后重载为LOAD，再减到current
            elapsed += start + (SysTick->LOAD - current);
        }
        start = current;  // 更新基准值
    }
}

/**
  * @brief  毫秒级延时（直接调用HAL库）
  * @param  ms: 延时时长，单位毫秒
  */
void Delay_ms(uint32_t ms)
{
    HAL_Delay(ms);
}
