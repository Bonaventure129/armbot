// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from armbot_msgs:action/ArmbotTask.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "armbot_msgs/action/armbot_task.hpp"


#ifndef ARMBOT_MSGS__ACTION__DETAIL__ARMBOT_TASK__BUILDER_HPP_
#define ARMBOT_MSGS__ACTION__DETAIL__ARMBOT_TASK__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "armbot_msgs/action/detail/armbot_task__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace armbot_msgs
{

namespace action
{

namespace builder
{

class Init_ArmbotTask_Goal_command
{
public:
  Init_ArmbotTask_Goal_command()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  ::armbot_msgs::action::ArmbotTask_Goal command(::armbot_msgs::action::ArmbotTask_Goal::_command_type arg)
  {
    msg_.command = std::move(arg);
    return std::move(msg_);
  }

private:
  ::armbot_msgs::action::ArmbotTask_Goal msg_;
};

}  // namespace builder

}  // namespace action

template<typename MessageType>
auto build();

template<>
inline
auto build<::armbot_msgs::action::ArmbotTask_Goal>()
{
  return armbot_msgs::action::builder::Init_ArmbotTask_Goal_command();
}

}  // namespace armbot_msgs


namespace armbot_msgs
{

namespace action
{

namespace builder
{

class Init_ArmbotTask_Result_message
{
public:
  explicit Init_ArmbotTask_Result_message(::armbot_msgs::action::ArmbotTask_Result & msg)
  : msg_(msg)
  {}
  ::armbot_msgs::action::ArmbotTask_Result message(::armbot_msgs::action::ArmbotTask_Result::_message_type arg)
  {
    msg_.message = std::move(arg);
    return std::move(msg_);
  }

private:
  ::armbot_msgs::action::ArmbotTask_Result msg_;
};

class Init_ArmbotTask_Result_success
{
public:
  Init_ArmbotTask_Result_success()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_ArmbotTask_Result_message success(::armbot_msgs::action::ArmbotTask_Result::_success_type arg)
  {
    msg_.success = std::move(arg);
    return Init_ArmbotTask_Result_message(msg_);
  }

private:
  ::armbot_msgs::action::ArmbotTask_Result msg_;
};

}  // namespace builder

}  // namespace action

template<typename MessageType>
auto build();

template<>
inline
auto build<::armbot_msgs::action::ArmbotTask_Result>()
{
  return armbot_msgs::action::builder::Init_ArmbotTask_Result_success();
}

}  // namespace armbot_msgs


namespace armbot_msgs
{

namespace action
{

namespace builder
{

class Init_ArmbotTask_Feedback_status
{
public:
  Init_ArmbotTask_Feedback_status()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  ::armbot_msgs::action::ArmbotTask_Feedback status(::armbot_msgs::action::ArmbotTask_Feedback::_status_type arg)
  {
    msg_.status = std::move(arg);
    return std::move(msg_);
  }

private:
  ::armbot_msgs::action::ArmbotTask_Feedback msg_;
};

}  // namespace builder

}  // namespace action

template<typename MessageType>
auto build();

template<>
inline
auto build<::armbot_msgs::action::ArmbotTask_Feedback>()
{
  return armbot_msgs::action::builder::Init_ArmbotTask_Feedback_status();
}

}  // namespace armbot_msgs


namespace armbot_msgs
{

namespace action
{

namespace builder
{

class Init_ArmbotTask_SendGoal_Request_goal
{
public:
  explicit Init_ArmbotTask_SendGoal_Request_goal(::armbot_msgs::action::ArmbotTask_SendGoal_Request & msg)
  : msg_(msg)
  {}
  ::armbot_msgs::action::ArmbotTask_SendGoal_Request goal(::armbot_msgs::action::ArmbotTask_SendGoal_Request::_goal_type arg)
  {
    msg_.goal = std::move(arg);
    return std::move(msg_);
  }

private:
  ::armbot_msgs::action::ArmbotTask_SendGoal_Request msg_;
};

class Init_ArmbotTask_SendGoal_Request_goal_id
{
public:
  Init_ArmbotTask_SendGoal_Request_goal_id()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_ArmbotTask_SendGoal_Request_goal goal_id(::armbot_msgs::action::ArmbotTask_SendGoal_Request::_goal_id_type arg)
  {
    msg_.goal_id = std::move(arg);
    return Init_ArmbotTask_SendGoal_Request_goal(msg_);
  }

private:
  ::armbot_msgs::action::ArmbotTask_SendGoal_Request msg_;
};

}  // namespace builder

}  // namespace action

template<typename MessageType>
auto build();

template<>
inline
auto build<::armbot_msgs::action::ArmbotTask_SendGoal_Request>()
{
  return armbot_msgs::action::builder::Init_ArmbotTask_SendGoal_Request_goal_id();
}

}  // namespace armbot_msgs


namespace armbot_msgs
{

namespace action
{

namespace builder
{

class Init_ArmbotTask_SendGoal_Response_stamp
{
public:
  explicit Init_ArmbotTask_SendGoal_Response_stamp(::armbot_msgs::action::ArmbotTask_SendGoal_Response & msg)
  : msg_(msg)
  {}
  ::armbot_msgs::action::ArmbotTask_SendGoal_Response stamp(::armbot_msgs::action::ArmbotTask_SendGoal_Response::_stamp_type arg)
  {
    msg_.stamp = std::move(arg);
    return std::move(msg_);
  }

private:
  ::armbot_msgs::action::ArmbotTask_SendGoal_Response msg_;
};

class Init_ArmbotTask_SendGoal_Response_accepted
{
public:
  Init_ArmbotTask_SendGoal_Response_accepted()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_ArmbotTask_SendGoal_Response_stamp accepted(::armbot_msgs::action::ArmbotTask_SendGoal_Response::_accepted_type arg)
  {
    msg_.accepted = std::move(arg);
    return Init_ArmbotTask_SendGoal_Response_stamp(msg_);
  }

private:
  ::armbot_msgs::action::ArmbotTask_SendGoal_Response msg_;
};

}  // namespace builder

}  // namespace action

template<typename MessageType>
auto build();

template<>
inline
auto build<::armbot_msgs::action::ArmbotTask_SendGoal_Response>()
{
  return armbot_msgs::action::builder::Init_ArmbotTask_SendGoal_Response_accepted();
}

}  // namespace armbot_msgs


namespace armbot_msgs
{

namespace action
{

namespace builder
{

class Init_ArmbotTask_SendGoal_Event_response
{
public:
  explicit Init_ArmbotTask_SendGoal_Event_response(::armbot_msgs::action::ArmbotTask_SendGoal_Event & msg)
  : msg_(msg)
  {}
  ::armbot_msgs::action::ArmbotTask_SendGoal_Event response(::armbot_msgs::action::ArmbotTask_SendGoal_Event::_response_type arg)
  {
    msg_.response = std::move(arg);
    return std::move(msg_);
  }

private:
  ::armbot_msgs::action::ArmbotTask_SendGoal_Event msg_;
};

class Init_ArmbotTask_SendGoal_Event_request
{
public:
  explicit Init_ArmbotTask_SendGoal_Event_request(::armbot_msgs::action::ArmbotTask_SendGoal_Event & msg)
  : msg_(msg)
  {}
  Init_ArmbotTask_SendGoal_Event_response request(::armbot_msgs::action::ArmbotTask_SendGoal_Event::_request_type arg)
  {
    msg_.request = std::move(arg);
    return Init_ArmbotTask_SendGoal_Event_response(msg_);
  }

private:
  ::armbot_msgs::action::ArmbotTask_SendGoal_Event msg_;
};

class Init_ArmbotTask_SendGoal_Event_info
{
public:
  Init_ArmbotTask_SendGoal_Event_info()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_ArmbotTask_SendGoal_Event_request info(::armbot_msgs::action::ArmbotTask_SendGoal_Event::_info_type arg)
  {
    msg_.info = std::move(arg);
    return Init_ArmbotTask_SendGoal_Event_request(msg_);
  }

private:
  ::armbot_msgs::action::ArmbotTask_SendGoal_Event msg_;
};

}  // namespace builder

}  // namespace action

template<typename MessageType>
auto build();

template<>
inline
auto build<::armbot_msgs::action::ArmbotTask_SendGoal_Event>()
{
  return armbot_msgs::action::builder::Init_ArmbotTask_SendGoal_Event_info();
}

}  // namespace armbot_msgs


namespace armbot_msgs
{

namespace action
{

namespace builder
{

class Init_ArmbotTask_GetResult_Request_goal_id
{
public:
  Init_ArmbotTask_GetResult_Request_goal_id()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  ::armbot_msgs::action::ArmbotTask_GetResult_Request goal_id(::armbot_msgs::action::ArmbotTask_GetResult_Request::_goal_id_type arg)
  {
    msg_.goal_id = std::move(arg);
    return std::move(msg_);
  }

private:
  ::armbot_msgs::action::ArmbotTask_GetResult_Request msg_;
};

}  // namespace builder

}  // namespace action

template<typename MessageType>
auto build();

template<>
inline
auto build<::armbot_msgs::action::ArmbotTask_GetResult_Request>()
{
  return armbot_msgs::action::builder::Init_ArmbotTask_GetResult_Request_goal_id();
}

}  // namespace armbot_msgs


namespace armbot_msgs
{

namespace action
{

namespace builder
{

class Init_ArmbotTask_GetResult_Response_result
{
public:
  explicit Init_ArmbotTask_GetResult_Response_result(::armbot_msgs::action::ArmbotTask_GetResult_Response & msg)
  : msg_(msg)
  {}
  ::armbot_msgs::action::ArmbotTask_GetResult_Response result(::armbot_msgs::action::ArmbotTask_GetResult_Response::_result_type arg)
  {
    msg_.result = std::move(arg);
    return std::move(msg_);
  }

private:
  ::armbot_msgs::action::ArmbotTask_GetResult_Response msg_;
};

class Init_ArmbotTask_GetResult_Response_status
{
public:
  Init_ArmbotTask_GetResult_Response_status()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_ArmbotTask_GetResult_Response_result status(::armbot_msgs::action::ArmbotTask_GetResult_Response::_status_type arg)
  {
    msg_.status = std::move(arg);
    return Init_ArmbotTask_GetResult_Response_result(msg_);
  }

private:
  ::armbot_msgs::action::ArmbotTask_GetResult_Response msg_;
};

}  // namespace builder

}  // namespace action

template<typename MessageType>
auto build();

template<>
inline
auto build<::armbot_msgs::action::ArmbotTask_GetResult_Response>()
{
  return armbot_msgs::action::builder::Init_ArmbotTask_GetResult_Response_status();
}

}  // namespace armbot_msgs


namespace armbot_msgs
{

namespace action
{

namespace builder
{

class Init_ArmbotTask_GetResult_Event_response
{
public:
  explicit Init_ArmbotTask_GetResult_Event_response(::armbot_msgs::action::ArmbotTask_GetResult_Event & msg)
  : msg_(msg)
  {}
  ::armbot_msgs::action::ArmbotTask_GetResult_Event response(::armbot_msgs::action::ArmbotTask_GetResult_Event::_response_type arg)
  {
    msg_.response = std::move(arg);
    return std::move(msg_);
  }

private:
  ::armbot_msgs::action::ArmbotTask_GetResult_Event msg_;
};

class Init_ArmbotTask_GetResult_Event_request
{
public:
  explicit Init_ArmbotTask_GetResult_Event_request(::armbot_msgs::action::ArmbotTask_GetResult_Event & msg)
  : msg_(msg)
  {}
  Init_ArmbotTask_GetResult_Event_response request(::armbot_msgs::action::ArmbotTask_GetResult_Event::_request_type arg)
  {
    msg_.request = std::move(arg);
    return Init_ArmbotTask_GetResult_Event_response(msg_);
  }

private:
  ::armbot_msgs::action::ArmbotTask_GetResult_Event msg_;
};

class Init_ArmbotTask_GetResult_Event_info
{
public:
  Init_ArmbotTask_GetResult_Event_info()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_ArmbotTask_GetResult_Event_request info(::armbot_msgs::action::ArmbotTask_GetResult_Event::_info_type arg)
  {
    msg_.info = std::move(arg);
    return Init_ArmbotTask_GetResult_Event_request(msg_);
  }

private:
  ::armbot_msgs::action::ArmbotTask_GetResult_Event msg_;
};

}  // namespace builder

}  // namespace action

template<typename MessageType>
auto build();

template<>
inline
auto build<::armbot_msgs::action::ArmbotTask_GetResult_Event>()
{
  return armbot_msgs::action::builder::Init_ArmbotTask_GetResult_Event_info();
}

}  // namespace armbot_msgs


namespace armbot_msgs
{

namespace action
{

namespace builder
{

class Init_ArmbotTask_FeedbackMessage_feedback
{
public:
  explicit Init_ArmbotTask_FeedbackMessage_feedback(::armbot_msgs::action::ArmbotTask_FeedbackMessage & msg)
  : msg_(msg)
  {}
  ::armbot_msgs::action::ArmbotTask_FeedbackMessage feedback(::armbot_msgs::action::ArmbotTask_FeedbackMessage::_feedback_type arg)
  {
    msg_.feedback = std::move(arg);
    return std::move(msg_);
  }

private:
  ::armbot_msgs::action::ArmbotTask_FeedbackMessage msg_;
};

class Init_ArmbotTask_FeedbackMessage_goal_id
{
public:
  Init_ArmbotTask_FeedbackMessage_goal_id()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_ArmbotTask_FeedbackMessage_feedback goal_id(::armbot_msgs::action::ArmbotTask_FeedbackMessage::_goal_id_type arg)
  {
    msg_.goal_id = std::move(arg);
    return Init_ArmbotTask_FeedbackMessage_feedback(msg_);
  }

private:
  ::armbot_msgs::action::ArmbotTask_FeedbackMessage msg_;
};

}  // namespace builder

}  // namespace action

template<typename MessageType>
auto build();

template<>
inline
auto build<::armbot_msgs::action::ArmbotTask_FeedbackMessage>()
{
  return armbot_msgs::action::builder::Init_ArmbotTask_FeedbackMessage_goal_id();
}

}  // namespace armbot_msgs

#endif  // ARMBOT_MSGS__ACTION__DETAIL__ARMBOT_TASK__BUILDER_HPP_
