"""Shared vocabulary for the voice node and the task server (keep in sync with the URDF)."""

ARM_JOINTS = ["joint_1", "joint_2", "joint_3", "joint_4", "joint_5"]
GRIPPER_JOINT = "centre_gear_joint"

# Limits from armbot.urdf.xacro, pulled in by MARGIN so a target never sits exactly on a limit.
MARGIN = 0.02
_HALF_PI = 1.5707          # a hair under pi/2 (the URDF value is 1.5707079632)
LIMITS = {
    "joint_1": (-_HALF_PI + MARGIN, _HALF_PI - MARGIN),
    "joint_2": (-0.5 + MARGIN, _HALF_PI - MARGIN),
    "joint_3": (-_HALF_PI + MARGIN, _HALF_PI - MARGIN),
    "joint_4": (-_HALF_PI + MARGIN, 1.0 - MARGIN),
    "joint_5": (-0.5 + MARGIN, _HALF_PI - MARGIN),
    GRIPPER_JOINT: (0.0, 1.75),          # URDF range is 0 .. 1.8
}
GRIPPER_OPEN = 1.75
GRIPPER_CLOSED = 0.0

STEP_SMALL = 0.10      # radians per voice command (about 6 degrees)
STEP_BIG = 0.35        # about 20 degrees

# command id -> (joint, direction). Directions come from the URDF axes: TEST each one in
# Gazebo and flip the sign here if the arm moves the wrong way.
MOVES = {
    "turn_left":   ("joint_1", +1),
    "turn_right":  ("joint_1", -1),
    "raise_arm":   ("joint_2", +1),
    "lower_arm":   ("joint_2", -1),
    "extend_arm":  ("joint_3", -1),
    "retract_arm": ("joint_3", +1),
    "roll_left":   ("joint_4", +1),
    "roll_right":  ("joint_4", -1),
    "wrist_up":    ("joint_5", +1),
    "wrist_down":  ("joint_5", -1),
}

# spoken phrase -> command id
WAKE_WORD = "robot"
PHRASES = {
    "turn left": "turn_left",
    "turn right": "turn_right",
    "raise arm": "raise_arm",
    "lower arm": "lower_arm",
    "extend arm": "extend_arm",
    "retract arm": "retract_arm",
    "roll left": "roll_left",
    "roll right": "roll_right",
    "wrist up": "wrist_up",
    "wrist down": "wrist_down",
    "open gripper": "open_gripper",
    "open hand": "open_gripper",
    "release": "open_gripper",
    "close gripper": "close_gripper",
    "close hand": "close_gripper",
    "grab": "close_gripper",
    "home": "home",
    "go home": "home",
    "save position": "save_position",
    "go to saved position": "go_saved_position",
    "small steps": "small_steps",
    "big steps": "big_steps",
    "stop": "stop",
}


def clamp(joint, value):
    low, high = LIMITS[joint]
    return max(low, min(high, value))