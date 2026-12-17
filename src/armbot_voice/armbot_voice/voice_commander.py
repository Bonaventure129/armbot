#!/usr/bin/env python3
"""
voice_commander - listens to the microphone (offline, Vosk) and sends commands
to the task server (/armbot_task), which moves the robot through MoveIt.

Say the wake word first:  "robot turn left", "robot open gripper", "robot go home" ...
"stop" always works, with or without the wake word.

    ros2 run armbot_voice voice_commander            # voice
    ros2 run armbot_voice voice_commander --text     # type the commands instead
    ros2 run armbot_voice voice_commander --list-devices
(See the README steps: Vosk must be importable by the Python that runs this node.)
"""
import argparse
import json
import os
import queue
import sys
import threading

import rclpy
from armbot_msgs.action import ArmbotTask
from rclpy.action import ActionClient
from rclpy.node import Node
from rclpy.utilities import remove_ros_args

from armbot_voice import commands as cmd


def build_grammar(require_wake):
    """Closed list of sentences for Vosk: far more accurate than free speech."""
    phrases = list(cmd.PHRASES)
    if require_wake:
        phrases = [f"{cmd.WAKE_WORD} {p}" for p in phrases if p != "stop"] + ["stop"]
        phrases.append(f"{cmd.WAKE_WORD} stop")
    return phrases + ["[unk]"]


class VoiceCommander(Node):
    def __init__(self, require_wake):
        super().__init__("voice_commander")
        self.require_wake = require_wake
        self.client = ActionClient(self, ArmbotTask, "armbot_task")

    def process_text(self, text):
        words = text.lower().replace("[unk]", " ").split()
        if not words:
            return
        woke = words[0] == cmd.WAKE_WORD
        if woke:
            words = words[1:]
        phrase = " ".join(words)
        print(f'heard: "{text}"')

        command = cmd.PHRASES.get(phrase)
        if command is None:
            print("   (not a known command)")
            return
        if command != "stop" and self.require_wake and not woke:
            print(f'   (ignored, start with "{cmd.WAKE_WORD}")')
            return
        self.send(command)

    def send(self, command):
        if not self.client.server_is_ready():
            print("   task server is not running (ros2 run armbot_voice task_server)")
            return
        goal = ArmbotTask.Goal()
        goal.command = command
        print(f"   -> {command}")
        self.client.send_goal_async(goal).add_done_callback(self._on_goal_response)

    def _on_goal_response(self, future):
        handle = future.result()
        if not handle.accepted:
            print("   task rejected")
            return
        handle.get_result_async().add_done_callback(self._on_result)

    def _on_result(self, future):
        result = future.result().result
        print(f"   {'done' if result.success else 'failed'}: {result.message}")


def text_loop(commander):
    print("Type a command (e.g. 'turn left', 'open gripper', 'go home', 'stop'). Ctrl-D to quit.")
    while True:
        try:
            line = input("> ")
        except EOFError:
            return
        commander.process_text(line)


def voice_loop(commander, args):
    import sounddevice as sd
    from vosk import KaldiRecognizer, Model, SetLogLevel

    SetLogLevel(0 if args.verbose else -1)
    model_path = os.path.expanduser(args.model)
    if not os.path.isdir(model_path):
        sys.exit(f"Vosk model not found at {model_path}")
    recognizer = KaldiRecognizer(Model(model_path), args.rate,
                                 json.dumps(build_grammar(commander.require_wake)))
    audio = queue.Queue()

    def on_audio(indata, frames, time_info, status):
        if status:
            print(status, file=sys.stderr)
        audio.put(bytes(indata))

    with sd.RawInputStream(samplerate=args.rate, blocksize=4000, device=args.device,
                           dtype="int16", channels=1, callback=on_audio):
        prefix = f'"{cmd.WAKE_WORD} ..."' if commander.require_wake else "a command"
        print(f'Listening. Say {prefix}; say "stop" to halt. Ctrl-C to quit.')
        while True:
            data = audio.get()
            if recognizer.AcceptWaveform(data):
                text = json.loads(recognizer.Result()).get("text", "").strip()
                if text and text != "[unk]":
                    commander.process_text(text)


def main():
    parser = argparse.ArgumentParser(description="Voice control for the armbot")
    parser.add_argument("--text", action="store_true", help="type commands instead of speaking")
    parser.add_argument("--model", default="~/vosk-model-small-en-us-0.15",
                        help="path to the unzipped Vosk model")
    parser.add_argument("--device", default=None, help="microphone number or name")
    parser.add_argument("--rate", type=int, default=16000, help="microphone sample rate")
    parser.add_argument("--no-wake-word", action="store_true",
                        help=f'do not require "{cmd.WAKE_WORD}" before commands')
    parser.add_argument("--list-devices", action="store_true")
    parser.add_argument("--verbose", action="store_true", help="show Vosk log messages")
    args = parser.parse_args(remove_ros_args(sys.argv)[1:])

    if args.list_devices:
        import sounddevice as sd
        print(sd.query_devices())
        return
    if args.device is not None and args.device.isdigit():
        args.device = int(args.device)

    rclpy.init()
    commander = VoiceCommander(require_wake=not (args.no_wake_word or args.text))
    threading.Thread(target=rclpy.spin, args=(commander,), daemon=True).start()
    try:
        if args.text:
            text_loop(commander)
        else:
            voice_loop(commander, args)
    except KeyboardInterrupt:
        pass
    finally:
        rclpy.try_shutdown()


if __name__ == "__main__":
    main()