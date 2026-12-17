# Your first app

A Starlight app built inside PeOS, with what PeOS already has: Orbit (the
Terminal), Voyager (the text editor) and `starbuild`. Nothing to install,
nothing to set up on another computer. Ten minutes.

You need PeOS running: installed, or the live ISO in a virtual machine (the
[download page](https://peoverse.com/en/download.html) has the steps for
QEMU, VirtualBox, VMware and UTM).

## 1. Copy the example

Open Orbit, the Terminal: the `>_` icon in the dock. Make a folder for your
projects and copy the example app into it:

```sh
mkdir /projects
cp -r /system/sdk/examples/hello_starlight /projects/hello
```

`/system` cannot be written: you work on your copy. The project has three
parts:

- `src/main.c`: the program;
- `bundle/app.ini`: the app's name, size, place in the dock and what it may
  do (its capabilities);
- `resources/en/String.lang`, `resources/it/String.lang`: its words, in
  English and in Italian.

## 2. Build it

```sh
starbuild /projects/hello -o /apps/hello.app
```

`starbuild` compiles `src/` with PeOS's C compiler (`pecc`), copies `bundle/`
and `resources/`, and writes the app to `/apps/hello.app`:

```
starbuild: compiling...
starbuild: /apps/hello.app is ready
```

After a few seconds an **H** shows up in the dock (an app with no icon of its
own gets the first letter of its name). Click it: a window with a number,
**Count** and **Reset**.

## 3. Change it

Open the words of the app in Voyager:

```sh
open /projects/hello/resources/en/String.lang
```

Change the line `title=Hello` to `title=My first app` and save (Ctrl+S):
it is the heading inside the window. The name in the dock is `title=` in
`bundle/app.ini`.

Then the program: `open /projects/hello/src/main.c`. Read it through: it is
short and commented, and it has the shape every app has (draw, take the
events, wait). In `main()` find

```c
if (ev.type == SLUI_EVENT_BUTTON && ev.id == ID_COUNT) state.clicks++;
```

and make each click count ten:

```c
if (ev.type == SLUI_EVENT_BUTTON && ev.id == ID_COUNT) state.clicks += 10;
```

Save, close the app's window, build again and open it from the dock:

```sh
starbuild /projects/hello -o /apps/hello.app
```

The same command replaces the app that is there. If the compiler finds a
mistake, it says the file and the line, and `/apps/hello.app` stays as it was.

`pecc` is a C99 compiler with PeOS's C library: `stdio.h` (with `printf`
and `snprintf`, `%f` and `%g` too), `stdlib.h`, `string.h`, `math.h` and
`double` work, as the [C library](../api-reference.md#libpeos-files-and-folders)
says.

## 4. Where things are kept

On an installed PeOS, `/projects` and `/apps` stay on the disk. In the live
session everything is in memory and goes when the computer is turned off:
copy your project somewhere (a USB stick shows up as `/media1`) before.

Code written on another computer comes in the same way: a USB stick (in a
virtual machine, a disk image given to it as a USB disk) shows up as
`/media1`, and

```sh
cp -r /media1/calc /projects/calc
starbuild /projects/calc -o /apps/calc.app
```

Curiosity (the files app) copies too: drag the folder from the stick to
`/projects`.

## Next

- [The shape of an app](../api-reference.md#the-shape-of-an-app): the loop every app has, and why it
  draws only when something changed.
- [Layout and controls](../api-reference.md#slui-frames-and-layout): buttons, fields, lists,
  and a layout that follows the window's size.
- [Events and the keyboard](../api-reference.md#slui-events): what the app gets when the
  user clicks or types.
- [GCC, make and Python](inside-peos.md): bigger programs, built inside
  PeOS.
