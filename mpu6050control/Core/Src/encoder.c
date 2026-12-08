#include "main.h"
#include "encoder.h"
#include "tim.h"

#define ENCODER_A_PIN GPIO_PIN_0
#define ENCODER_TIMER_HZ 100000U  // TIM4 每 10 us 加 1
#define ENCODER_STOP_MS 500U      // 小于 TIM4 的 655.36 ms 回绕周期
#define ENCODER_COUNTS_PER_A_PERIOD 4
// 课件编码器为 11 对极，减速比为 30613/1500，TIM2 采用四倍频计数。
#define ENCODER_COUNTS_PER_OUTPUT_REV (11.0f * ENCODER_COUNTS_PER_A_PERIOD * (30613.0f / 1500.0f))

static uint16_t last_count;
static TIM_HandleTypeDef encoder_timer;

// EXTI0 更新这些数据，主循环读取一份同时刻的快照。
static volatile uint8_t have_edge;
static volatile uint16_t last_edge_ticks;
static volatile uint16_t last_edge_count;
static volatile uint32_t last_edge_ms;
static volatile uint16_t period_ticks;
static volatile int8_t direction;

void encoder_init(void)
{
    __HAL_TIM_SET_COUNTER(&htim2, 0);
    last_count = 0;
    if (HAL_TIM_Encoder_Start(&htim2, TIM_CHANNEL_ALL) != HAL_OK) {
        Error_Handler();
    }

    // TIM2 数转过的步数，TIM4 只走时间。
    uint32_t timer_clock_hz = HAL_RCC_GetPCLK1Freq();
    if (timer_clock_hz != HAL_RCC_GetHCLKFreq()) {
        timer_clock_hz *= 2U;  // APB1 有分频时，定时器时钟为 PCLK1 的两倍
    }
    __HAL_RCC_TIM4_CLK_ENABLE();
    encoder_timer.Instance = TIM4;
    encoder_timer.Init.Prescaler = timer_clock_hz / ENCODER_TIMER_HZ - 1U;
    encoder_timer.Init.CounterMode = TIM_COUNTERMODE_UP;
    encoder_timer.Init.Period = 65535U;
    encoder_timer.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    encoder_timer.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
    if (HAL_TIM_Base_Init(&encoder_timer) != HAL_OK ||
        HAL_TIM_Base_Start(&encoder_timer) != HAL_OK) {
        Error_Handler();
    }

    // PA0 仍是 TIM2 的 A 相输入，同时用 EXTI0 给每次上升沿记时间。
    GPIO_InitTypeDef input = {0};
    input.Pin = ENCODER_A_PIN;
    input.Mode = GPIO_MODE_IT_RISING;
    input.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(GPIOA, &input);
    __HAL_GPIO_EXTI_CLEAR_IT(ENCODER_A_PIN);
    HAL_NVIC_ClearPendingIRQ(EXTI0_IRQn);
    HAL_NVIC_SetPriority(EXTI0_IRQn, 1U, 0U);
    HAL_NVIC_EnableIRQ(EXTI0_IRQn);
}

int16_t encoder_delta(void)
{
    uint16_t current_count = __HAL_TIM_GET_COUNTER(&htim2);
    int16_t delta = (int16_t)(current_count - last_count);
    last_count = current_count;

    return delta;
}

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    if (GPIO_Pin != ENCODER_A_PIN) {
        return;
    }

    uint16_t ticks = (uint16_t)__HAL_TIM_GET_COUNTER(&encoder_timer);
    uint16_t count = (uint16_t)__HAL_TIM_GET_COUNTER(&htim2);
    uint32_t now_ms = HAL_GetTick();

    // 同方向相邻 A 相上升沿之间，TIM2 四倍频计数恰好变化 +4 或 -4。
    int16_t delta = (int16_t)(uint16_t)(count - last_edge_count);
    period_ticks = 0U;
    if (have_edge && now_ms - last_edge_ms < ENCODER_STOP_MS &&
        (delta == ENCODER_COUNTS_PER_A_PERIOD || delta == -ENCODER_COUNTS_PER_A_PERIOD)) {
        period_ticks = (uint16_t)(ticks - last_edge_ticks);
        direction = delta > 0 ? 1 : -1;
    }

    last_edge_ticks = ticks;
    last_edge_count = count;
    last_edge_ms = now_ms;
    have_edge = 1U;
}

float encoder_read_rpm(float *period_ms)
{
    // 短暂屏蔽中断，避免周期、方向和边沿时间分别读到不同脉冲的数据。
    uint32_t interrupt_state = __get_PRIMASK();
    __disable_irq();
    uint32_t age_ms = HAL_GetTick() - last_edge_ms;
    uint16_t ticks_since_edge = (uint16_t)(__HAL_TIM_GET_COUNTER(&encoder_timer) - last_edge_ticks);
    uint16_t measured_ticks = period_ticks;
    int8_t measured_direction = direction;
    if (age_ms >= ENCODER_STOP_MS) {
        have_edge = 0U;
        period_ticks = 0U;
        measured_ticks = 0U;
    }
    __set_PRIMASK(interrupt_state);

    *period_ms = 0.0f;
    if (measured_ticks == 0U) {
        return 0.0f;
    }

    // 等下一沿的时间若超过上一周期，用已经等了多久估计当前周期。
    uint16_t effective_ticks = ticks_since_edge > measured_ticks ? ticks_since_edge : measured_ticks;
    *period_ms = effective_ticks * (1000.0f / ENCODER_TIMER_HZ);

    const float counts_per_output_rev = ENCODER_COUNTS_PER_OUTPUT_REV;
    if (counts_per_output_rev <= 0.0f) {
        return 0.0f;
    }

    return measured_direction * ENCODER_COUNTS_PER_A_PERIOD * (60.0f * ENCODER_TIMER_HZ) /
           (counts_per_output_rev * effective_ticks);
}
