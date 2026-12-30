# Starlight app bundle
title={{APP_NAME}}
# The app manager's filter: sistema (system), strumenti (tools) or svago (fun).
# The values are PeOS's own names, the same in every language.
category={{CATEGORY}}
# For PeStore: the version, who made it, and its shelf there:
# strumenti (tools), giochi (games), media, sviluppo (development) or internet.
version=1.0.0
author=
store_category=strumenti
# In the dock from the start; without it the app is only in the app manager,
# until the user pins it.
dock=yes
exec=./app.bin
args=
# Rights the app may use, comma separated: fs.read, fs.write, network,
# net.listen, audio, microphone, camera, gamepad, gpu, jit, process, shm,
# fileop, screen.capture, display, input, mount, disks.admin, audio.capture, power, time,
# install, manage, debug, service, nic, bluetooth, bluetooth.devices, network.admin
# (what each allows: https://peoverse.com/en/developer/guides/app-ini.html).
# Omitted = fs.read only.
capabilities=fs.read
# Folders the app may touch, as path:rights (r, w or rw), for example
#   paths=/documents:rw, /starlight/config/{{APP_ID}}:rw
# Without it the app reads only its own folder (app.bin, resources/): most
# apps need no more. PeStore shows this list to who installs the app.
icon=
# The body's size when the window opens (the frame is Starlight's).
width={{WIDTH}}
height={{HEIGHT}}
# The window can be resized down to min_width x min_height (default: width x
# height) and up to max_width x max_height (default: the screen).
# resizable=0 keeps it at width x height.
{{SIZE_LIMITS}}

{{WIDGET_SECTION}}[resources]
# icon=./resources/icon.png
