// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from armbot_msgs:action/ArmbotTask.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "armbot_msgs/action/armbot_task.h"


#ifndef ARMBOT_MSGS__ACTION__DETAIL__ARMBOT_TASK__STRUCT_H_
#define ARMBOT_MSGS__ACTION__DETAIL__ARMBOT_TASK__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

// Include directives for member types
// Member 'command'
#include "rosidl_runtime_c/string.h"

/// Struct defined in action/ArmbotTask in the package armbot_msgs.
typedef struct armbot_msgs__action__ArmbotTask_Goal
{
  rosidl_runtime_c__String command;
} armbot_msgs__action__ArmbotTask_Goal;

// Struct for a sequence of armbot_msgs__action__ArmbotTask_Goal.
typedef struct armbot_msgs__action__ArmbotTask_Goal__Sequence
{
  armbot_msgs__action__ArmbotTask_Goal * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} armbot_msgs__action__ArmbotTask_Goal__Sequence;

// Constants defined in the message

// Include directives for member types
// Member 'message'
// already included above
// #include "rosidl_runtime_c/string.h"

/// Struct defined in action/ArmbotTask in the package armbot_msgs.
typedef struct armbot_msgs__action__ArmbotTask_Result
{
  bool success;
  rosidl_runtime_c__String message;
} armbot_msgs__action__ArmbotTask_Result;

// Struct for a sequence of armbot_msgs__action__ArmbotTask_Result.
typedef struct armbot_msgs__action__ArmbotTask_Result__Sequence
{
  armbot_msgs__action__ArmbotTask_Result * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} armbot_msgs__action__ArmbotTask_Result__Sequence;

// Constants defined in the message

// Include directives for member types
// Member 'status'
// already included above
// #include "rosidl_runtime_c/string.h"

/// Struct defined in action/ArmbotTask in the package armbot_msgs.
typedef struct armbot_msgs__action__ArmbotTask_Feedback
{
  rosidl_runtime_c__String status;
} armbot_msgs__action__ArmbotTask_Feedback;

// Struct for a sequence of armbot_msgs__action__ArmbotTask_Feedback.
typedef struct armbot_msgs__action__ArmbotTask_Feedback__Sequence
{
  armbot_msgs__action__ArmbotTask_Feedback * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} armbot_msgs__action__ArmbotTask_Feedback__Sequence;

// Constants defined in the message

// Include directives for member types
// Member 'goal_id'
#include "unique_identifier_msgs/msg/detail/uuid__struct.h"
// Member 'goal'
#include "armbot_msgs/action/detail/armbot_task__struct.h"

/// Struct defined in action/ArmbotTask in the package armbot_msgs.
typedef struct armbot_msgs__action__ArmbotTask_SendGoal_Request
{
  unique_identifier_msgs__msg__UUID goal_id;
  armbot_msgs__action__ArmbotTask_Goal goal;
} armbot_msgs__action__ArmbotTask_SendGoal_Request;

// Struct for a sequence of armbot_msgs__action__ArmbotTask_SendGoal_Request.
typedef struct armbot_msgs__action__ArmbotTask_SendGoal_Request__Sequence
{
  armbot_msgs__action__ArmbotTask_SendGoal_Request * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} armbot_msgs__action__ArmbotTask_SendGoal_Request__Sequence;

// Constants defined in the message

// Include directives for member types
// Member 'stamp'
#include "builtin_interfaces/msg/detail/time__struct.h"

/// Struct defined in action/ArmbotTask in the package armbot_msgs.
typedef struct armbot_msgs__action__ArmbotTask_SendGoal_Response
{
  bool accepted;
  builtin_interfaces__msg__Time stamp;
} armbot_msgs__action__ArmbotTask_SendGoal_Response;

// Struct for a sequence of armbot_msgs__action__ArmbotTask_SendGoal_Response.
typedef struct armbot_msgs__action__ArmbotTask_SendGoal_Response__Sequence
{
  armbot_msgs__action__ArmbotTask_SendGoal_Response * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} armbot_msgs__action__ArmbotTask_SendGoal_Response__Sequence;

// Constants defined in the message

// Include directives for member types
// Member 'info'
#include "service_msgs/msg/detail/service_event_info__struct.h"

// constants for array fields with an upper bound
// request
enum
{
  armbot_msgs__action__ArmbotTask_SendGoal_Event__request__MAX_SIZE = 1
};
// response
enum
{
  armbot_msgs__action__ArmbotTask_SendGoal_Event__response__MAX_SIZE = 1
};

/// Struct defined in action/ArmbotTask in the package armbot_msgs.
typedef struct armbot_msgs__action__ArmbotTask_SendGoal_Event
{
  service_msgs__msg__ServiceEventInfo info;
  armbot_msgs__action__ArmbotTask_SendGoal_Request__Sequence request;
  armbot_msgs__action__ArmbotTask_SendGoal_Response__Sequence response;
} armbot_msgs__action__ArmbotTask_SendGoal_Event;

// Struct for a sequence of armbot_msgs__action__ArmbotTask_SendGoal_Event.
typedef struct armbot_msgs__action__ArmbotTask_SendGoal_Event__Sequence
{
  armbot_msgs__action__ArmbotTask_SendGoal_Event * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} armbot_msgs__action__ArmbotTask_SendGoal_Event__Sequence;

// Constants defined in the message

// Include directives for member types
// Member 'goal_id'
// already included above
// #include "unique_identifier_msgs/msg/detail/uuid__struct.h"

/// Struct defined in action/ArmbotTask in the package armbot_msgs.
typedef struct armbot_msgs__action__ArmbotTask_GetResult_Request
{
  unique_identifier_msgs__msg__UUID goal_id;
} armbot_msgs__action__ArmbotTask_GetResult_Request;

// Struct for a sequence of armbot_msgs__action__ArmbotTask_GetResult_Request.
typedef struct armbot_msgs__action__ArmbotTask_GetResult_Request__Sequence
{
  armbot_msgs__action__ArmbotTask_GetResult_Request * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} armbot_msgs__action__ArmbotTask_GetResult_Request__Sequence;

// Constants defined in the message

// Include directives for member types
// Member 'result'
// already included above
// #include "armbot_msgs/action/detail/armbot_task__struct.h"

/// Struct defined in action/ArmbotTask in the package armbot_msgs.
typedef struct armbot_msgs__action__ArmbotTask_GetResult_Response
{
  int8_t status;
  armbot_msgs__action__ArmbotTask_Result result;
} armbot_msgs__action__ArmbotTask_GetResult_Response;

// Struct for a sequence of armbot_msgs__action__ArmbotTask_GetResult_Response.
typedef struct armbot_msgs__action__ArmbotTask_GetResult_Response__Sequence
{
  armbot_msgs__action__ArmbotTask_GetResult_Response * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} armbot_msgs__action__ArmbotTask_GetResult_Response__Sequence;

// Constants defined in the message

// Include directives for member types
// Member 'info'
// already included above
// #include "service_msgs/msg/detail/service_event_info__struct.h"

// constants for array fields with an upper bound
// request
enum
{
  armbot_msgs__action__ArmbotTask_GetResult_Event__request__MAX_SIZE = 1
};
// response
enum
{
  armbot_msgs__action__ArmbotTask_GetResult_Event__response__MAX_SIZE = 1
};

/// Struct defined in action/ArmbotTask in the package armbot_msgs.
typedef struct armbot_msgs__action__ArmbotTask_GetResult_Event
{
  service_msgs__msg__ServiceEventInfo info;
  armbot_msgs__action__ArmbotTask_GetResult_Request__Sequence request;
  armbot_msgs__action__ArmbotTask_GetResult_Response__Sequence response;
} armbot_msgs__action__ArmbotTask_GetResult_Event;

// Struct for a sequence of armbot_msgs__action__ArmbotTask_GetResult_Event.
typedef struct armbot_msgs__action__ArmbotTask_GetResult_Event__Sequence
{
  armbot_msgs__action__ArmbotTask_GetResult_Event * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} armbot_msgs__action__ArmbotTask_GetResult_Event__Sequence;

// Constants defined in the message

// Include directives for member types
// Member 'goal_id'
// already included above
// #include "unique_identifier_msgs/msg/detail/uuid__struct.h"
// Member 'feedback'
// already included above
// #include "armbot_msgs/action/detail/armbot_task__struct.h"

/// Struct defined in action/ArmbotTask in the package armbot_msgs.
typedef struct armbot_msgs__action__ArmbotTask_FeedbackMessage
{
  unique_identifier_msgs__msg__UUID goal_id;
  armbot_msgs__action__ArmbotTask_Feedback feedback;
} armbot_msgs__action__ArmbotTask_FeedbackMessage;

// Struct for a sequence of armbot_msgs__action__ArmbotTask_FeedbackMessage.
typedef struct armbot_msgs__action__ArmbotTask_FeedbackMessage__Sequence
{
  armbot_msgs__action__ArmbotTask_FeedbackMessage * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} armbot_msgs__action__ArmbotTask_FeedbackMessage__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // ARMBOT_MSGS__ACTION__DETAIL__ARMBOT_TASK__STRUCT_H_
