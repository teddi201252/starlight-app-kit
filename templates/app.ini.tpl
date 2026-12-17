# Starlight app bundle
title={{APP_NAME}}
# The app manager's filter: sistema, strumenti or svago.
category={{CATEGORY}}
# For PeStore (make publish): the version, who made it, and its shelf there:
# strumenti, giochi, media, sviluppo or internet.
version=1.0.0
author=
store_category=strumenti
# In the dock from the start; without it the app is only in the app manager,
# until the user pins it.
dock=yes
exec=./app.bin
args=
# Rights the app may use, comma separated: fs.read, fs.write, network, audio,
# process, shm, display, input, mount, power, install, manage, debug, service,
# nic (what each allows: docs/api-reference.md, Capabilities and paths).
# Omitted = fs.read only.
capabilities=fs.read
# Parts of the filesystem the app may touch, as path:rights (r, w or rw).
# Omitted = read-only access to everything (/:r).
paths=/:r
icon=
# The body's size when the window opens (the frame is Starlight's).
width={{WIDTH}}
height={{HEIGHT}}
# The window can be resized down to min_width x min_height (default: width x
# height) and up to max_width x max_height (default: the screen).
# resizable=0 keeps it at width x height.
{{SIZE_LIMITS}}

[resources]
# icon=./resources/icon.png
