# Web Browser Simulator

A command-line web browser simulator written in C. It models tabs, back/forward history, bookmarks and page loading, and each feature is built on the data structure that fits it best.

No real network access is involved. Visiting a page just simulates loading its files.

## Features

- **Tabs:** open, close, list and switch between multiple tabs
- **History:** per-tab back and forward navigation
- **Bookmarks:** add, list and delete bookmarks, with duplicates rejected
- **Loading queue:** each visit simulates loading `index.html`, `style.css` and `script.js`, and you can queue your own downloads
- **Browser bar:** a text bar shows the active tab, back/forward availability and the current URL

## Data structures

| Feature | Structure | Notes |
|---|---|---|
| Back / forward history | Stack (array) | 100 pages per stack. Visiting pushes, back pops, a new visit clears forward |
| Page loading and downloads | Queue (linked list) | Front and rear pointers, first in, first out |
| Tabs | Singly linked list | Each tab holds its URL and its own two stacks |
| Bookmarks | Dynamic array | Starts at 2 slots and doubles with `realloc` when full |

## Commands

| Command | Description |
|---|---|
| `visit <url>` | Navigate the active tab to a URL |
| `back` | Go to the previous page |
| `forward` | Go to the next page |
| `history` | Show the back stack, current page and forward stack |
| `newtab` | Open a new tab |
| `closetab [id]` | Close a tab (the active tab if no id is given) |
| `tabs` | List all tabs; the active tab is marked with `*` |
| `switch <id>` | Switch to the tab with the given id |
| `bookmark` | Bookmark the current page |
| `bookmarks` | List all bookmarks |
| `delbookmark <n>` | Delete bookmark number n |
| `download <file>` | Add a file to the loading queue |
| `queue` | Display the loading queue |
| `process` | Process the next file in the queue |
| `help` | Display the command list |
| `exit` | Quit the program |

## Example session

```
> visit example.com
  Opening example.com ...
  Loading example.com/index.html       [##########] done
  Loading example.com/style.css        [##########] done
  Loading example.com/script.js        [##########] done
> bookmark
  Bookmarked example.com
> newtab
  Opened tab 2
> tabs
 tabs
   [1]example.com
  *[2]about:blank
```

## Project structure

```
.
├── CMakeLists.txt
├── include/
│   ├── common.h      shared constants (URL length)
│   ├── stack.h       history stack
│   ├── queue.h       loading queue
│   ├── tabs.h        tab list
│   ├── browser.h     visit, back, forward
│   ├── bookmarks.h   bookmark array
│   ├── loader.h      simulated page loading
│   └── ui.h          top bar and help text
└── src/
    ├── main.c        command loop
    ├── stack.c
    ├── queue.c
    ├── tabs.c
    ├── browser.c
    ├── bookmarks.c
    ├── loader.c
    └── ui.c
```

## Build and run

Requirements: a C17 compiler (GCC, Clang or MSVC) and CMake 3.20 or newer.

### With CMake

```bash
cmake -S . -B build
cmake --build build
./build/Web_Browser_Simulator        # on Windows: build\Web_Browser_Simulator.exe
```

### With CLion

Open the project folder, let CLion load the CMake project, select the `Web_Browser_Simulator` configuration and press Run. Type commands in the Run window.

## Limitations

- History holds at most 100 pages per direction. Further visits are refused.
- URLs are limited to 255 characters.
- Bookmarks are not saved between runs.
- Nothing is actually downloaded. Loading is simulated with a short delay.

