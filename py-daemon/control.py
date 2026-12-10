import os
import pwd
import shutil
import subprocess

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
