import time
import serial                                   # pyserial
from serial.tools import list_ports             # pyserial
from pycaw.pycaw import AudioUtilities          # pycaw

VID, PID = 0xCAFE, 0x4001
REFRESH_S = 2.0


def get_endpoint():
    dev = AudioUtilities.GetSpeakers()
    if hasattr(dev, "EndpointVolume"):
        return dev.EndpointVolume
    from comtypes import CLSCTX_ALL
    from ctypes import cast, POINTER
    from pycaw.pycaw import IAudioEndpointVolume
    iface = dev.Activate(IAudioEndpointVolume._iid_, CLSCTX_ALL, None)
    return cast(iface, POINTER(IAudioEndpointVolume))


def find_port():
    for p in list_ports.comports():
        if p.vid == VID and p.pid == PID:
            return p.device
    return None


def main():
    while True:
        port = find_port()
        if not port:
            time.sleep(1)
            continue
        try:
            with serial.Serial(port, 115200, timeout=0.05) as ser:
                print("Connected on", port)
                vol = None
                last_refresh = 0
                last_sent = -1
                last_mute = -1
                buf = b""

                while True:
                    if vol is None or time.time() - last_refresh > REFRESH_S:
                        try:
                            new_vol = get_endpoint()
                            if new_vol is not vol:
                                last_sent = -1
                                last_mute = -1
                            vol = new_vol
                        except Exception as e:
                            print("No audio device:", e)
                            vol = None
                        last_refresh = time.time()

                    buf += ser.read(64)
                    while b"\n" in buf:
                        line, buf = buf.split(b"\n", 1)
                        line = line.strip()
                        if vol is None:
                            continue
                        try:
                            if line == b"M":                         # mute toggle
                                vol.SetMute(not vol.GetMute(), None)
                            elif line.startswith(b"V"):              # volume step, e.g. V+2
                                try:
                                    step = int(line[1:])
                                except ValueError:
                                    continue
                                cur = vol.GetMasterVolumeLevelScalar()
                                new = max(0.0, min(1.0, cur + step / 100))
                                vol.SetMasterVolumeLevelScalar(new, None)
                        except Exception as e:
                            print("Audio error:", e)
                            vol = None

                    if vol is not None:
                        try:
                            cur = round(vol.GetMasterVolumeLevelScalar() * 100)
                            if cur != last_sent:
                                ser.write(f"H{cur}\n".encode())
                                last_sent = cur
                            muted = int(vol.GetMute())
                            if muted != last_mute:
                                ser.write(f"M{muted}\n".encode())
                                last_mute = muted
                        except serial.SerialException:
                            raise
                        except Exception as e:
                            print("Audio error:", e)
                            vol = None

                    time.sleep(0.02)

        except serial.SerialException:
            print("Disconnected, retrying...")
            time.sleep(1)


main()

