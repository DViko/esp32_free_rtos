#pragma once

#include "tasks/task_config.hpp"

namespace motion::tasks
{

    template <typename TaskFunction, typename TaskContext>
    bool createTask(TaskFunction task_function, const TaskConfig& config, TaskContext* context, TaskHandle_t* task_handle = nullptr)
    {
        return xTaskCreatePinnedToCore
        (
            task_function,
            config.name,
            config.stack_size,
            context,
            config.priority,
            task_handle,
            config.core
        ) == pdPASS;
    }

}