# Kebun 
Kebun is a pomodoro timer with an added feature of growing your own trees and
keeping a forest full of them. Using it is quite straight forward:

## Global
Here is a list of global controls

| Key | Action |
| --- | --- |
| `Tab` / `Shift-Tab` | Switch between the Dashboard, Forest and Focus|
| `h` / `l` | Browse left and right. |
| `j` / `k` | Browse up and down.|
| `q` | Quit. |

When a focus session or a break runs out, the terminal beeps and a desktop
notification is shown, if `notify-send` (from libnotify) is installed.

The bottom line lists the keys for the tab you're on. When typing a name or a
length, `Enter` saves and `Esc` cancels.

## Dashboard 
Most of the controls are here, with the lists of your tracked activities,
current active timer, and overview of your forest.

| Key | Action |
| --- | --- |
| `h` / `l` | Focus on the side list and controls. |
| `j` / `k` | Browse the list or controls.|
| `Enter` / `Space` | Pick the activity, or trigger the control. |
| `a` | Add an activity. |
| `r` | Rename the activity. |
| `x` | Remove the activity. Trees grown for it keep its name. |
| `+` / `-` | Lengthen or shorten the selected timer by a minute. |

Pressing `Enter` on a timer's length lets you type it in. Focus sessions last
from 1 to 180 minutes, and breaks up to 60. A break of 0 turns breaks off.
Each finished focus session is followed by a break, which you can start or
skip.

The activity can only be changed while the timer is stopped. Activities and
timer lengths are saved to `~/.kebun/settings`. A tree is grown
each time a session runs to completion.

## Forest
This is where your trees go. They lie in a 2d plane. You can browse the map
using wasd, or jump to each one using the list.

| Key | Action |
| --- | --- |
| `w` / `a` / `s` / `d` | Move around the map. |
| `j` / `k` | Jump to the next or previous tree in the list. |
| `Enter` | Look at the selected tree up close. |
| `c` | Center the map on the selected tree. |
| `r` | Name the selected tree. An empty name takes it away. |

Up close, the tree fills the map, beside its name, species, activity, and when
it was grown. `j` / `k` go to the previous or next tree, and `Esc` or `Enter`
goes back to the map.

Starting a session plants a tree of a random species and seed, which grows as
the timer goes on. Stopping the session early discards it.

A growing tree can be named too, and keeps its name once grown. Finished trees
and their names are saved to `~/.kebun/trees` and loaded the next time you open
Kebun. Quitting in the middle of a session discards the growing tree.

## Focus 
Nothing but a timer, displaying session time, remaining time, and activity name.
Press `Space` to start, pause, or resume.
