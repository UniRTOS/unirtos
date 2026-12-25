/**
 * @file ql_os.c
 * @author ZhangYuanyuan (yuan.zhang@quectel.com)
 * @brief 
 * @version 0.1
 * @date 2024-04-24
 * 
 * Copyright (c) 2024, Quectel Wireless Solutions Co., Ltd. All rights reserved. Quectel Wireless Solutions Proprietary and Confidential.
 * 
 * I
 */
#include "ql_os.h"

#include "cmsis_gcc.h"
#include "FreeRTOS.h"
#include "timers.h"
#include "task.h"
#include "queue.h"
#include "semphr.h"
#include "event_groups.h"
#include "components/system.h"

/// @brief 任务通知位最大值
#define MAX_BITS_TASK_NOTIFY      31U
#define TASK_FLAGS_INVALID_BITS (~((1UL << MAX_BITS_TASK_NOTIFY)  - 1U))

static SPINLOCK_SECTION portMUX_TYPE ql_os_spin_lock = portMUX_INITIALIZER_UNLOCKED;

/// @brief 将ms的事件转换为系统对应的tick，并且考虑waitforver的情况
/// @param ms 
/// @return 
static UINT32 ms_to_ticks(UINT32 ms)
{
    if(ms == portMAX_DELAY)
    {
        return portMAX_DELAY;
    }
    if(ms == 0)
    {
        return ms;
    }
    return BK_MS_TO_TICKS(ms);
}

/**
 * @brief 任务创建接口
 * 
 * @param task_ref 指向任务句柄的指针,可以参考 @link ql_task_t @endlink
 * @param stack_size 设置任务的栈空间大小，单位：字节为单位 
 * @param priority 设置任务优先级，优先级的数值越小越其优先级越低，此外优先级最大支持到32级，也就是 0 ～ 31的取值范围
 * @param task_name 任务名字，最大长度不超过64个字节，如果不需要设置，可以设置为：NULL
 * @param task_entry 任务入口函数
 * @param argv 需要传递给任务入口函数的参数，可以设置为：NULL
 * @return QL_RET 是否创建成功
 *  @retval QL_RET_OK 创建成功 
 * 
 */
QL_RET ql_os_task_create(   
    ql_task_t *task_ref,
    UINT32 stack_size,
    UINT8 priority,
    CHAR* task_name,
    VOID (*task_entry)(VOID *),
    VOID *argv
)
{
    if(qTRUE == xTaskCreate((TaskFunction_t)task_entry, 
                            task_name,
                            stack_size/sizeof(portSTACK_TYPE), 
                            (VOID*)argv, 
                            priority, 
                            (TaskHandle_t*)task_ref))
    {
        return QL_OS_OK;
    }
    else
    {
        return QL_OS_TASK_CREATE_FAIL;
    }

}

/**
 * @brief 任务删除接口
 * 
 * @param task_ref 任务句柄 @link ql_task_t @endlink
 * @return QL_RET 是否删除成功
 *  @retval QL_RET_OK 删除成功
 */
QL_RET ql_os_task_delete(
    ql_task_t task_ref
)
{
    if(NULL == task_ref)
    {
        vTaskDelete(NULL);
    }
    else
    {
        vTaskDelete((TaskHandle_t)task_ref);
    }
    return QL_OS_OK;
}

/**
 * @brief 任务挂起
 * 
 * @param task_ref 任务句柄 @link ql_task_t @endlink
 * @return QL_RET 任务挂起结果
 *  @retval QL_RET_OK 挂起成功
 */
QL_RET ql_os_task_suspend(
    ql_task_t task_ref
)
{
    vTaskSuspend((TaskHandle_t)task_ref);
    return QL_OS_OK;
}

/**
 * @brief 任务唤醒
 * 
 * @param task_ref 任务句柄 @link ql_task_t @endlink
 * @return QL_RET 任务唤醒结果
 *  @retval QL_RET_OK 唤醒成功
 */
QL_RET ql_os_task_resume(
    ql_task_t task_ref
)
{
    vTaskResume((TaskHandle_t)task_ref);
    return QL_OS_OK;
}

/**
 * @brief 获取当前任务的句柄
 * 
 * @param task_ref task_ref 指向任务句柄指针 @link ql_task_t @endlink
 * @return QL_RET 获取是否成功
 *  @retval QL_RET_OK 获取成功
 * 
 * @attention 需要在任务的执行函数中调用，获取但前任务的句柄
 * 
 */
QL_RET ql_os_task_get_current_ref(
    ql_task_t *task_ref
)
{
    *task_ref = xTaskGetCurrentTaskHandle();
    return QL_OS_OK;
}

/**
 * @brief 调整任务优先级
 * 
 * @param task_ref task_ref 任务句柄 @link ql_task_t @endlink
 * @param new_priority 设置任务优先级，优先级的数值越小越其优先级越低，此外优先级最大支持到32级，也就是 0 ～ 31的取值范围
 * @return QL_RET 
 *  @retval QL_RET_OK 设置成功
 */
QL_RET ql_os_task_priority_change(
    ql_task_t task_ref,
    UINT8 new_priority
)
{
    if(NULL == task_ref)
    {
        return -1;
    }
    vTaskPrioritySet(task_ref, new_priority);
    return QL_OS_OK;
}

/**
 * @brief 
 * 
 * @param task_ref 
 * @param flags 
 * @return QL_RET 
 */
QL_RET ql_os_task_notify_set(ql_task_t task_ref, UINT32 flags)
{
    if(NULL == task_ref || ((flags & TASK_FLAGS_INVALID_BITS) != 0U))
    {
        return -1;
    }
    TaskHandle_t hTask = (TaskHandle_t)task_ref;
    BaseType_t yield;
    if(0U != __get_IPSR())
    {   
        //在中断中
        yield = pdFALSE;
        (void)xTaskNotifyFromISR(hTask, flags, eSetBits, &yield);
        portEND_SWITCHING_ISR(yield);
    }
    else
    {
        (void)xTaskNotify(hTask, flags, eSetBits);
    }
    return QL_OS_OK;
}

/**
 * @brief 
 * 
 * @param timeout 
 * @return UINT32 
 */
UINT32 ql_os_task_notify_wait(UINT32 timeout)
{
    UINT32 rflags, nval;
    BaseType_t rval;
    if(0U != __get_IPSR())
    {   
        //在中断中
        return -1;
    }
    rval = xTaskNotifyWait(1, 1, (uint32_t *)&nval, ms_to_ticks(timeout));

    if(rval == qTRUE)
    {
        rflags = nval;
        return rflags;
    }
    else
    {
        return -1;
    }
}

/**
 * @brief 毫秒级延时
 * 
 * @param ms 延时时间，或者休眠时间
 * @return VOID 
 * 
 * @note 此函数接口是需要有操作系统的支持，如果没有运行RTOS系统，此函数无法生效，且可能会异常。
 */
VOID ql_os_task_sleep_ms(UINT32 ms)
{
    vTaskDelay(BK_MS_TO_TICKS(ms));
}

/**
 * @brief 秒级延时
 * 
 * @param ms 延时时间，或者休眠时间
 * @return VOID 
 * 
 * @note 此函数接口是需要有操作系统的支持，如果没有运行RTOS系统，此函数无法生效，且可能会异常。
 */
VOID ql_os_task_sleep_s(UINT32 s)
{
    vTaskDelay(1000 * s / portTICK_PERIOD_MS);
}

/**
 * @brief 获取系统自启动以来的运行时间
 * 
 * @return UINT32 返回系统运行的时间，单位为：ms
 * 
 * @details 系统从任务启动调度开始运行的时间，可以看作系统自重启或者上电后运行的时间，单位为ms
 */
UINT32 ql_os_uptime_ms(VOID)
{
    return xTaskGetTickCount() * portTICK_PERIOD_MS;
}

/**
 * @brief 系统进入临界区保护
 * 
 * @return QL_RET 
 * 
 * @note 此函数要和 @link ql_os_critical_exit @endlink 函数成配对使用
 */
QL_RET ql_os_critical_enter(VOID)
{
    taskENTER_CRITICAL(&ql_os_spin_lock);
    return QL_OS_OK;
}

/**
 * @brief 系统退出临界区保护
 * 
 * @return QL_RET 
 * 
 * @note 此函数要和 @link ql_os_critical_enter @endlink 函数成配对使用
 * 
 */
QL_RET ql_os_critical_exit(VOID)
{
    taskEXIT_CRITICAL(&ql_os_spin_lock);
    return QL_OS_OK;
}

/**
 * @brief 创建信号量
 * 
 * @param sema_ref 信号量句柄 @link ql_sem_t @endlink
 * @param max_count     可以到达的最大计数值
 * @param initial_count 创建信号量时分配给信号量的计数值
 * @return QL_RET 
 *  @retval QL_RET_OK 信号量创建成功
 * 
 */
QL_RET ql_os_semaphore_create(
    ql_sem_t *sema_ref,
    UINT32 max_count,
    UINT32 initial_count
)
{
    if(max_count < 1)
    {
        return QL_OS_SEMAPHORE_CREATE_FAIL;
    }

    *sema_ref = xSemaphoreCreateCounting(max_count, initial_count);
    // *sema_ref = xSemaphoreCreateBinary();
    if(NULL != *sema_ref)
    {
        return QL_OS_OK;
    }
    else
    {
        return QL_OS_SEMAPHORE_CREATE_FAIL;
    }
}

/**
 * @brief 获取信号量
 * 
 * @param sema_ref 信号量句柄,可以查看 @link ql_sem_t @endlink 
 * @param timeout 等待时间，单位为ms,另外可以查看 @link ql_wait_t @endlink
 * @return QL_RET 获取信号量是否成功
 *  @retval QL_RET_OK 获取信号量成功
 * 
 * @details 此函数可以直接在中断服务中使用，函数的实现已经作了是否在中断服务中调用的判断
 * 
 */
QL_RET ql_os_semaphore_wait(ql_sem_t sema_ref, UINT32 timeout)
{
    BaseType_t xHigherPriorityTaskWoken;
    if(0U != __get_IPSR())
    {
        xHigherPriorityTaskWoken = pdFALSE;
        xSemaphoreTakeFromISR((SemaphoreHandle_t)sema_ref, &xHigherPriorityTaskWoken);
        if(xHigherPriorityTaskWoken !=pdFALSE){
            return -1;
        }
    }else{
        if(pdTRUE != xSemaphoreTake((SemaphoreHandle_t)sema_ref, (timeout != 0xFFFFFFFFUL && timeout != 0) ? BK_MS_TO_TICKS(timeout): timeout)){
            return -1;
        }
    }
    return QL_OS_OK;
}

/**
 * @brief 释放信号量
 * 
 * @param sema_ref sema_ref 信号量句柄 @link ql_sem_t @endlink
 * @return QL_RET 
 *  @retval QL_RET_OK 释放信号量成功
 * 
 * @details 此函数可以直接在中断服务中使用，函数的实现已经作了是否在中断服务中调用的判断
 * 
 */
QL_RET ql_os_semaphore_release(ql_sem_t sema_ref)
{
    BaseType_t xHigherPriorityTaskWoken;
    if(0U != __get_IPSR()){
        //在中断中
        xHigherPriorityTaskWoken = pdFALSE;
        if(pdPASS != xSemaphoreGiveFromISR((SemaphoreHandle_t)sema_ref, &xHigherPriorityTaskWoken))
        {
            return -1;
        }
        if(xHigherPriorityTaskWoken !=pdFALSE){
            portEND_SWITCHING_ISR(xHigherPriorityTaskWoken);
        }
    }else{
        if(xSemaphoreGive((SemaphoreHandle_t)sema_ref) != pdPASS){
            return -1;
        }
    }
    return QL_OS_OK;    
}

/**
 * @brief 获取信号量的值
 * 
 * @param sema_ref sema_ref 信号量句柄 @link ql_sem_t @endlink
 * @param cnt_ptr 指向用来存放信号量值的变量的指针
 * @return QL_RET 
 *  @retval QL_RET_OK 执行成功
 */
QL_RET ql_os_semaphore_get_cnt(ql_sem_t sema_ref, UINT32 *cnt_ptr)
{
    *cnt_ptr = uxSemaphoreGetCount(sema_ref);
    return QL_OS_OK;    
}

/**
 * @brief 删除信号量
 * 
 * @param sema_ref sema_ref 信号量句柄 @link ql_sem_t @endlink
 * @return QL_RET 
 * @retval QL_RET_OK 执行成功
 */
QL_RET ql_os_semaphore_delete(ql_sem_t sema_ref)
{
    if(sema_ref != NULL)
    {
        vSemaphoreDelete(sema_ref);
        return QL_OS_OK;
    }
    return QL_OS_SEMAPHORE_DELETE_FAIL;
}

/**
 * @brief 创建互斥信号量
 * 
 * @param mutex_ref 互斥锁句柄指针 @link ql_mutex_t @endlink
 * @return QL_RET 
 * @retval QL_RET_OK 互斥锁创建成功
 * 
 * 
 * 
 */
QL_RET ql_os_mutex_create(ql_mutex_t *mutex_ref)
{
    *mutex_ref = xSemaphoreCreateMutex();
    if(*mutex_ref != NULL)
    {
        return QL_OS_OK;
    }
    return QL_OS_MUTEX_CREATE_FAIL;
}

/**
 * @brief 互斥锁上锁
 * 
 * @param mutex_ref 互斥锁句柄 @link ql_mutex_t @endlink
 * @return QL_RET 
 * @retval QL_RET_OK 上锁成功
 */
QL_RET ql_os_mutex_lock(ql_mutex_t mutex_ref)
{
    //在中断服务中不能使用mutex
    if(0U != __get_IPSR())
    {
        return -1;
    }
    //阻塞式获取，一直等待 指导获取到资源
    if(pdPASS != xSemaphoreTake((SemaphoreHandle_t)mutex_ref, portMAX_DELAY))
    {
        return -1;
    }
    return QL_OS_OK;    
}

/**
 * @brief 解锁互斥锁
 * 
 * @param mutex_ref 互斥锁句柄 @link ql_mutex_t @endlink
 * @return QL_RET 
 * @retval QL_RET_OK 互斥锁解锁成功
 */
QL_RET ql_os_mutex_unlock(ql_mutex_t mutex_ref)
{
    //在中断服务中不能使用mutex
    if(0U != __get_IPSR())
    {
        return -1;
    }
    if(pdPASS != xSemaphoreGive((SemaphoreHandle_t)mutex_ref))
    {
        return -1;
    }
    return QL_OS_OK;    
}

/**
 * @brief 删除互斥锁
 * 
 * @param mutex_ref 互斥锁句柄 @link ql_mutex_t @endlink
 * @return QL_RET QL_RET_OK 互斥锁删除成功
 */
QL_RET ql_os_mutex_delete(ql_mutex_t mutex_ref)
{
    TaskHandle_t t_h = NULL;
    if(0U != __get_IPSR())
    {
        t_h = xSemaphoreGetMutexHolderFromISR((SemaphoreHandle_t)mutex_ref);
    }else{
        t_h = xSemaphoreGetMutexHolder((SemaphoreHandle_t)mutex_ref);
    }
    if(NULL != t_h){
        return -1;
    }else{
        vSemaphoreDelete((SemaphoreHandle_t)mutex_ref);
        return QL_OS_OK;
    }    
}

/**
 * @brief 创建队列
 * 
 * @param msg_ref 队列句柄指针 @link ql_queue_t @endlink 
 * @param msg_size      队列中每个消息的最大长度，单位:byte
 * @param queue_length  队列最大长度，对应这队列可以存放item的数量
 * @return QL_RET 
 * @retval QL_RET_OK 队列创建成功
 */
QL_RET ql_os_queue_create(ql_queue_t *msg_ref, UINT32 msg_size, UINT32 queue_length)
{
    *msg_ref = xQueueCreate(queue_length, msg_size);
    if(*msg_ref != NULL)
    {
        return QL_OS_OK;
    }
    return QL_OS_QUEUE_CREATE_FAIL;
}

/**
 * @brief 获取队列中的消息
 * 
 * @param[in] msg_ref 队列句柄 @link ql_queue_t @endlink 
 * @param[out] recv_msg 对来存放队列消息的接收区指针
 * @param[in] timeout 获取队列中消息的等待时间 @link ql_wait_t @endlink 
 * @return QL_RET 
 * @retval QL_RET_OK 从队列中获取消息成功
 * 
 */
QL_RET ql_os_queue_wait(ql_queue_t msg_ref, UINT8 *recv_msg, UINT32 timeout)
{
    if(NULL == msg_ref || NULL == recv_msg)
    {
        return -1;
    }

    //判断是否在中断中
    if(0U != __get_IPSR())
    {
        //在中断中 从 FreeRTOSV7.3.0 开始，pxHigherPriorityTaskWoken 是一个可选参数，可设置为 NULL。
        if(pdFALSE == xQueueReceiveFromISR(msg_ref, (void *)recv_msg, NULL)){
            return -1;
        }
    }else{
        if(xQueueReceive(msg_ref, recv_msg, ms_to_ticks(timeout)) != pdTRUE){
            return -1;
        }
    }
    return QL_OS_OK;    
}

/**
 * @brief 向队列中发送消息
 * 
 * @param msg_ref msg_ref 队列句柄 @link ql_queue_t @endlink 
 * @param msg_ptr 需要发送至队列中的数据的指针地址
 * @param timeout 发送消息到队列中时的等待时间 @link ql_wait_t @endlink 
 * @return QL_RET 
 * @retval QL_RET_OK 消息发送成功
 */
QL_RET ql_os_queue_release(ql_queue_t msg_ref, UINT8 *msg_ptr, UINT32 timeout)
{
    //判断是否在中断中
    if(0U != __get_IPSR())
    {
        //从 FreeRTOSV7.3.0 开始，pxHigherPriorityTaskWoken 是一个可选参数，可设置为 NULL
        if(pdTRUE != xQueueSendFromISR(msg_ref, (void *)msg_ptr, NULL)){
            return -1;
        }
    }else{
        if(pdTRUE != xQueueSend(msg_ref, (void *)msg_ptr, ms_to_ticks(timeout))){
            return -1;
        }
    }
    return QL_OS_OK;        
}

/**
 * @brief 向队列中发送消息并放在队列的前端
 * 
 * @param msg_ref msg_ref 队列句柄 @link ql_queue_t @endlink 
 * @param msg_ptr 需要发送至队列中的数据的指针地址
 * @param timeout 发送消息到队列中时的等待时间 @link ql_wait_t @endlink 
 * @return QL_RET 
 * @retval QL_RET_OK 消息发送成功
 * 
 * @details 此接口一般用于消息需要优先处理的情况，此时可以调用次接口，将该消息插队到队列最前端，在下一次获取队列的时候进行处理。
 */
QL_RET ql_os_queue_post_front(ql_queue_t msg_ref, UINT8 *msg_ptr, UINT32 timeout)
{
    if(NULL == msg_ref || NULL == msg_ptr)
    {
        return -1;
    }
    //判断是否在中断中
    if(0U != __get_IPSR())
    {
        //从 FreeRTOSV7.3.0 开始，pxHigherPriorityTaskWoken 是一个可选参数，可设置为 NULL
        if(pdPASS != xQueueSendToFrontFromISR(msg_ref, (void *)msg_ptr, NULL)){
            return -1;
        }
    }else{
        if(pdPASS != xQueueSendToFront(msg_ref, (void *)msg_ptr, ms_to_ticks(timeout))){
            return -1;
        }
    }
    return QL_OS_OK;      
}

/**
 * @brief 删除队列
 * 
 * @param msg_ref msg_ref 队列句柄 @link ql_queue_t @endlink 
 * @return QL_RET 
 * @retval QL_RET_OK 队列删除成功
 */
QL_RET ql_os_queue_delete(ql_queue_t msg_ref)
{
    if(NULL == msg_ref)
    {
        return -1;
    }
    vQueueDelete((QueueHandle_t)msg_ref);
    return QL_OS_OK;
}



/**
 * @brief 创建软件定时器
 * 
 * @param timer_ref 软件定时器句柄指针 @link ql_timer_t @endlink 
 * @param period 定时器周期，单位为：ms
 * @param callback_routine 定时器回调处理函数
 * @param argv 需要传递给定时器回调函数的参数的指针，可以设置为：NULL
 * @param is_oneshot 是否为重载定时器
 * @return QL_RET 
 * @retval QL_RET_OK 软件定时器创建成功
 * 
 */
QL_RET ql_os_timer_create(
    ql_timer_t *timer_ref,
    UINT32 period,
    VOID (*callback_routine)(VOID *),
    VOID *argv,
    qBOOL is_oneshot
)
{
    timer_ref->function     = callback_routine;
    timer_ref->arg          = argv;
    timer_ref->is_oneshot   = is_oneshot;
    timer_ref->handle       = xTimerCreate( NULL, 
                                            BK_MS_TO_TICKS(period), 
                                            is_oneshot, 
                                            timer_ref, 
                                            (TimerCallbackFunction_t)callback_routine);
    if(timer_ref->handle != NULL)
    {
        return QL_OS_OK;
    }
    return QL_OS_TIMER_CREATE_FAIL;
}

/**
 * @brief 启动软件定时
 * 
 * @param timer_ref 软件定时器句柄 @link ql_timer_t @endlink 
 * @return QL_RET 
 * @retval QL_RET_OK 定时器启动成功
 */
QL_RET ql_os_timer_start(ql_timer_t timer_ref)
{
    if(NULL == timer_ref.handle)
    {
        return -1;
    }
    //判断是否在中断中
    if(0U != __get_IPSR())
    {
        BaseType_t xHigherPriorityTaskWoken = pdFALSE;
        if(xTimerStartFromISR(timer_ref.handle, &xHigherPriorityTaskWoken) != pdPASS)
        {
            /* The start command was not executed successfully.  Take appropriate action here. */
            return QL_OS_TIMER_START_FAIL;
        }
        /*  If xHigherPriorityTaskWoken equals pdTRUE, then a context switch
        should be performed.  The syntax required to perform a context switch
        from inside an ISR varies from port to port, and from compiler to
        compiler.  Inspect the demos for the port you are using to find the
        actual syntax required. */
        if( xHigherPriorityTaskWoken != pdFALSE )
        {
            /* Call the interrupt safe yield function here (actual function depends on the FreeRTOS port being used). */
            portEND_SWITCHING_ISR(xHigherPriorityTaskWoken);
        }
    }
    else
    {
        if(pdPASS != xTimerStart(timer_ref.handle, 0))
        {
            return QL_OS_TIMER_START_FAIL;
        }
    }
    return QL_OS_OK;    
}

/**
 * @brief 停止软件定时器
 * 
 * @param timer_ref 软件定时器句柄 @link ql_timer_t @endlink 
 * @return QL_RET 
 * @retval QL_RET_OK 停止软件定时器成功
 */
QL_RET ql_os_timer_stop(ql_timer_t timer_ref)
{
    if(NULL == timer_ref.handle)
    {
        return -1;
    }
    //判断是否在中断中
    if(0U != __get_IPSR())
    {
        BaseType_t xHigherPriorityTaskWoken = pdFALSE;

        /* The interrupt has occurred - simply stop the timer.
        xHigherPriorityTaskWoken was set to pdFALSE where it was defined
        (within this function).  As this is an interrupt service routine, only
        FreeRTOS API functions that end in "FromISR" can be used. */
        if( xTimerStopFromISR( timer_ref.handle, &xHigherPriorityTaskWoken ) != pdPASS )
        {
            /* The stop command was not executed successfully.  Take appropriate
            action here. */
            return QL_OS_TIMER_STOP_FAIL;
        }

        /* If xHigherPriorityTaskWoken equals pdTRUE, then a context switch
        should be performed.  The syntax required to perform a context switch
        from inside an ISR varies from port to port, and from compiler to
        compiler.  Inspect the demos for the port you are using to find the
        actual syntax required. */
        if( xHigherPriorityTaskWoken != pdFALSE )
        {
            /* Call the interrupt safe yield function here (actual function
            depends on the FreeRTOS port being used). */
            portEND_SWITCHING_ISR(xHigherPriorityTaskWoken);
        }
    }
    else
    {
        if(pdPASS != xTimerStop(timer_ref.handle, QL_WAIT_FOREVER))
        {
            return QL_OS_TIMER_STOP_FAIL;
        }
    }    
    return QL_OS_OK;
}

/**
 * @brief 删除软件定时器
 * 
 * @param timer_ref 软件定时器句柄 @link ql_timer_t @endlink 
 * @return QL_RET 
 * @retval QL_RET_OK 删除软件定时器成功
 */
QL_RET ql_os_timer_delete(ql_timer_t timer_ref)
{
    if(pdPASS != xTimerDelete(timer_ref.handle, QL_WAIT_FOREVER))
    {
        return QL_OS_TIMER_DELETE_FAIL;
    }
    timer_ref.handle    = NULL;
    timer_ref.function  = NULL;
    timer_ref.arg       = NULL;
    return QL_OS_OK;
}

/**
 * @brief 更改软定时器定时周期
 * 
 * @param timer_ref 软件定时器句柄 @link ql_timer_t @endlink 
 * @param period 定时器周期，单位为ms
 * @return QL_RET 
 * @retval QL_RET_OK 执行成功
 */
QL_RET ql_os_timer_change_period(ql_timer_t timer_ref, UINT32 period)
{
    if(NULL == timer_ref.handle)
    {
        return -1;
    }
    //判断是否在中断中
    if(0U != __get_IPSR())
    {
        BaseType_t xHigherPriorityTaskWoken = pdFALSE;

        /* The interrupt has occurred - simply stop the timer.
        xHigherPriorityTaskWoken was set to pdFALSE where it was defined
        (within this function).  As this is an interrupt service routine, only
        FreeRTOS API functions that end in "FromISR" can be used. */
        if( xTimerChangePeriodFromISR( timer_ref.handle, BK_MS_TO_TICKS(period), &xHigherPriorityTaskWoken ) != pdPASS )
        {
            /* The stop command was not executed successfully.  Take appropriate
            action here. */
            return QL_OS_TIMER_CHANGE_PERIOD_FAIL;
        }

        /* If xHigherPriorityTaskWoken equals pdTRUE, then a context switch
        should be performed.  The syntax required to perform a context switch
        from inside an ISR varies from port to port, and from compiler to
        compiler.  Inspect the demos for the port you are using to find the
        actual syntax required. */
        if( xHigherPriorityTaskWoken != pdFALSE )
        {
            /* Call the interrupt safe yield function here (actual function
            depends on the FreeRTOS port being used). */
            portEND_SWITCHING_ISR(xHigherPriorityTaskWoken);
        }
    }
    else
    {
        if(pdPASS != xTimerChangePeriod(timer_ref.handle, BK_MS_TO_TICKS(period), 0))
        {
            return QL_OS_TIMER_CHANGE_PERIOD_FAIL;
        }
    }    
    return QL_OS_OK;    
}

/**
 * @brief 判断软定时器是否处在运行状态
 * 
 * @param timer_ref 软件定时器句柄 @link ql_timer_t @endlink 
 * @return qBOOL
 * @retval qTRUE 表示该定时器正在运行
 * @retval qFLASH 表示定时器未在运行
 */
qBOOL ql_os_timer_is_running(ql_timer_t timer_ref)
{
    return (xTimerIsTimerActive(timer_ref.handle) != 0) ? qTRUE : qFALSE;
}



/**
 * @brief 创建事件组
 * 
 * @param event_group_ref 事件组句柄指针 @link ql_event_group_t @endlink
 * @return QL_RET 
 * @retval QL_RET_OK 创建成功
 */
QL_RET ql_os_event_group_create(ql_event_group_t *event_group_ref)
{
    *event_group_ref = xEventGroupCreate();
    if(NULL != *event_group_ref)
    {
        return QL_OS_OK;
    }
    return QL_OS_EVENT_GROUP_CREATE_FAIL;
}

/**
 * @brief 删除事件组
 * 
 * @param event_group_ref 事件组句柄 @link ql_event_group_t @endlink 
 * @return QL_RET 
 * @retval QL_RET_OK 删除事件组成功
 */
QL_RET ql_os_event_group_delete(ql_event_group_t event_group_ref)
{
    if(event_group_ref == NULL)
    {
        return -1;
    }
    vEventGroupDelete((EventGroupHandle_t)event_group_ref);
    return QL_OS_OK;
}

/**
 * @brief 获取事件组事件标志
 * 
 * @param event_group_ref 事件组句柄 @link ql_event_group_t @endlink 
 * @return UINT32 
 */
UINT32 ql_os_event_group_get_bits(ql_event_group_t event_group_ref)
{
    if(NULL == event_group_ref)
    {
        return -1;
    }
    //判断是否在中断中
    if(0U != __get_IPSR())
    {
        return xEventGroupGetBitsFromISR((EventGroupHandle_t)event_group_ref);
    }
    else
    {
        return xEventGroupGetBits((EventGroupHandle_t)event_group_ref);
    }
} 

/**
 * @brief 等待事件组事件
 * 
 * @param event_group_ref 事件组句柄 @link ql_event_group_t @endlink 
 * @param bits_wait_for 等待发生的事件组标志
 * @param clear_on_exit 退出时清除对应的事件标志位
 * @param wait_all_bits 等待所有的事件都发生
 * @param timeout 等待超时事件发生的超时事件 @link ql_wait_t @endlink 
 * @return @link UINT32 @endlink 事件组事件标志，每一个bit位代表一种事件
 */
UINT32 ql_os_event_group_wait_bits(
    ql_event_group_t event_group_ref,
    const UINT32 bits_wait_for,
    const qBOOL clear_on_exit,
    const qBOOL wait_all_bits,
    UINT32 timeout
)
{
    return xEventGroupWaitBits((EventGroupHandle_t)event_group_ref, bits_wait_for, clear_on_exit, wait_all_bits, (timeout == QL_WAIT_FOREVER || timeout == QL_NO_WAIT)? timeout : BK_MS_TO_TICKS(timeout));
}

/**
 * @brief 清除事件组的事件标志位
 * 
 * @param event_group_ref 事件组句柄 @link ql_event_group_t @endlink 
 * @param val 要清除的事件标志位
 * @return @link UINT32 @endlink 清除后的事件组状态
 * 
 */
UINT32 ql_os_event_group_clear_bits(ql_event_group_t event_group_ref, const UINT32 val)
{
    if(NULL == event_group_ref)
    {
        return -1;
    }
    //判断是否在中断中
    if(0U != __get_IPSR())
    {
#if ( ( configUSE_TRACE_FACILITY == 1 ) && ( INCLUDE_xTimerPendFunctionCall == 1 ) && ( configUSE_TIMERS == 1 ) )
        return xEventGroupClearBitsFromISR(event_group_ref, val);
#else
        return 0;
#endif
    }
    else
    {
        return xEventGroupClearBits(event_group_ref, val);
    }
}

/**
 * @brief 设置事件组的事件，相当于释放事件
 * 
 * @param event_group_ref 事件组句柄 @link ql_event_group_t @endlink 
 * @param val 要设置的事件标志位，每个bit位代表一种事件，将对应bit置1,则表示对应的事件发生
 * @return @link UINT32 @endlink 设置事件标志位后的事件组事件状态数据,可以来确认对应的事件是否设置成功
 */
UINT32 ql_os_event_group_set_bits(ql_event_group_t event_group_ref, const UINT32 val)
{
    if(NULL == event_group_ref)
    {
        return -1;
    }
    UINT32 res;
    //判断是否在中断中
    if(0U != __get_IPSR())
    {
#if ( ( configUSE_TRACE_FACILITY == 1 ) && ( INCLUDE_xTimerPendFunctionCall == 1 ) && ( configUSE_TIMERS == 1 ) )
        BaseType_t task_woken = pdFALSE;
        res =  xEventGroupSetBitsFromISR(event_group_ref, val, &task_woken);
        portYIELD_FROM_ISR(task_woken);
#else
        return 0;
#endif
    }
    else
    {
        return xEventGroupSetBits(event_group_ref, val);
    }
    return res;
}
