# Starlight app bundle (built with the PeOS ports SDK: CMakeLists.txt)
title={{APP_NAME}}
# The app manager's filter: sistema, strumenti or svago.
category={{CATEGORY}}
# For PeStore (make publish): the version, who made it, and its shelf there.
version=1.0.0
author=
store_category={{STORE_CATEGORY}}
dock=yes
exec=./app.bin
args=
# What the template needs: {{CAPS_WHY}}
capabilities={{CAPS}}
paths=/:r
icon=
# The oldest PeOS it runs on: the ports SDK's version (Starlight does not
# start it on an older one, and says so).
min_peos={{MIN_PEOS}}
width={{WIDTH}}
height={{HEIGHT}}
{{SIZE_LIMITS}}

[resources]
# icon=./resources/icon.png
