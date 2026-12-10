# Opt-in: swap liblwip.a / libesp_netif.a in the Arduino framework libs with the
# patched ones from extras/Audio_IDF_MOD (high-bitrate stream fix). Enable with
# custom_audio_idf_mod = yes in platformio.ini. Originals kept as *.orig.
import os, shutil, filecmp
Import("env")

if env.GetProjectOption("custom_audio_idf_mod", "no").strip().lower() in ("yes", "true", "1"):
    libs_dir = env.PioPlatform().get_package_dir("framework-arduinoespressif32-libs")
    mcu = env.BoardConfig().get("build.mcu", "esp32s3")
    dst = os.path.join(libs_dir or "", mcu, "lib")
    src = os.path.join(env.subst("$PROJECT_DIR"), "extras", "Audio_IDF_MOD")
    if not libs_dir or not os.path.isdir(dst):
        print("audio_idf_mod: framework libs folder not found, skipped")
    else:
        for name in ("liblwip.a", "libesp_netif.a"):
            s, d = os.path.join(src, name), os.path.join(dst, name)
            if os.path.isfile(d) and filecmp.cmp(s, d, shallow=False):
                continue
            if os.path.isfile(d) and not os.path.isfile(d + ".orig"):
                shutil.copy2(d, d + ".orig")
            shutil.copy2(s, d)
            print("audio_idf_mod: patched " + d)
