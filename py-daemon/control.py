"""
This file is part of ESP32-SysMon.

ESP32-SysMon is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

SPDX-License-Identifier: GPL-3.0-or-later
License text: https://www.gnu.org/licenses/gpl-3.0.html
"""

import time
from evdev import UInput, ecodes as e

class SoundControl:
    def __init__(self):
        capabilities = {
            e.EV_KEY: [
                e.KEY_VOLUMEUP,
                e.KEY_VOLUMEDOWN,
                e.KEY_MUTE,
                e.KEY_PLAY,
                e.KEY_PAUSE,
                e.KEY_STOP,
                e.KEY_NEXTSONG,
                e.KEY_PREVIOUSSONG
            ]
        }
        self.user_input = UInput(capabilities, name="esp32-sysmon-daemon")

    def key_press(self, key_code: int):
        self.user_input.write(e.EV_KEY, key_code, 1)
        self.user_input.syn()
        time.sleep(0.01)
        self.user_input.write(e.EV_KEY, key_code, 0)
        self.user_input.syn()

    def up(self):
        self.key_press(e.KEY_VOLUMEUP)

    def down(self):
        self.key_press(e.KEY_VOLUMEDOWN)

    def mute(self):
        self.key_press(e.KEY_MUTE)

    def prev(self):
        self.key_press(e.KEY_PREVIOUSSONG)

    def play(self):
        self.key_press(e.KEY_PLAY)

    def stop(self):
        self.key_press(e.KEY_STOP)

    def pause(self):
        self.key_press(e.KEY_PAUSE)

    def next(self):
        self.key_press(e.KEY_NEXTSONG)

    def close(self):
        self.user_input.close()

'''
class VolumeControl:
    def __init__(self, target_uid: int = 1000):
        self.uid = target_uid
        pw = pwd.getpwuid(self.uid)
        self.gid = pw.pw_gid
        self.username = pw.pw_name

        # Готовим окружение целевого пользователя
        self.env = os.environ.copy()
        self.env["XDG_RUNTIME_DIR"] = f"/run/user/{self.uid}"
        self.env["HOME"] = pw.pw_dir
        self.env["USER"] = self.username
        self.env["LOGNAME"] = self.username

        # Определяем аудиосервер (PipeWire или PulseAudio)
        if shutil.which("wpctl"):
            self.backend = "pipewire"
        elif shutil.which("pactl"):
            self.backend = "pulse"
        else:
            self.backend = None

    def _run(self, cmd: list[str]):
        """Запускает команду с понижением прав до target_uid, если скрипт запущен от root"""
        kwargs = {"env": self.env, "check": False}
        if os.geteuid() == 0:
            kwargs["user"] = self.uid
            kwargs["group"] = self.gid
        subprocess.run(cmd, **kwargs)

    def set_volume(self, percent: int):
        percent = max(0, min(100, percent))
        if self.backend == "pipewire":
            self._run(["wpctl", "set-volume", "@DEFAULT_AUDIO_SINK@", f"{percent}%"])
        elif self.backend == "pulse":
            self._run(["pactl", "set-sink-volume", "@DEFAULT_SINK@", f"{percent}%"])

    def change_volume(self, delta: int):
        sign = "+" if delta >= 0 else "-"
        val = abs(delta)
        if self.backend == "pipewire":
            self._run(["wpctl", "set-volume", "-l", "1.0", "@DEFAULT_AUDIO_SINK@", f"{val}%{sign}"])
        elif self.backend == "pulse":
            self._run(["pactl", "set-sink-volume", "@DEFAULT_SINK@", f"{sign}{val}%"])

    def toggle_mute(self):
        if self.backend == "pipewire":
            self._run(["wpctl", "set-mute", "@DEFAULT_AUDIO_SINK@", "toggle"])
        elif self.backend == "pulse":
            self._run(["pactl", "set-sink-mute", "@DEFAULT_SINK@", "toggle"])
'''