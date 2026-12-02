# PlatformIO pre-script: env "weekN-M" bouwt de map "OS ESP/Week N/src/weekN-M".
# Zo heeft elke week een eigen src-map en worden .ino-bestanden niet samengevoegd.
import os, re
Import("env")
week = re.match(r"week(\d+)-", env["PIOENV"]).group(1)
env.Replace(PROJECT_SRC_DIR=os.path.join(env["PROJECT_DIR"], "OS ESP", "Week " + week, "src", env["PIOENV"]))
