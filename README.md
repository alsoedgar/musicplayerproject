# Custom Core Music Player Engine

**Why I chose this project:**
Whatsup, my name is Edgar and something I always wondered was, how does Spotify work? Well, it's a lot harder than you'd think. A lot of programs/apps that we use on a daily basis abstract the process in the backend so much, that we don't realize how complicated it is for simple functions (such as skipping songs, adding songs, or checking history). Anyways, this program is a simpler version of Spotify (music player engine) using some concepts that I have learned throughout my first year as a CS student @ UIC.

**Overview:**
This project is an interactive, multi-playlist console music player application built from scratch in C++. This project serves as a comprehensive showcase of foundational computer science data structures, low-level pointer manipulation, manual memory management, and file system persistence.

Instead of using standard template library (STL) containers for the core audio tracking state, all structural components—including sequential timeline queues, historical backtracking stacks, and playlist association models—were engineered completely from the ground up (meaning I created my own data structures and logic for most things!).

---

## 🚀 Key Features

- **Multi-Playlist Architecture:** Create, copy, and switch between multiple named playlists dynamically in memory.
- **Media Engine Controls:** Traditional media operations including `Play`, `Next Track`, and `Previous Track`.
- **Dual-Mode Backtracking:**
  - **Structural Navigation:** Move backward step-by-step through the layout order of the active playlist.
  - **Temporal Backtracking:** Step backward through your *exact listening timeline* across any structural playlist jumps utilizing a custom history stack.
- **Smart Data Persistence:** Save custom playlists to disk as text files, and load them instantly. Loading a file automatically updates the physical system and renames your workspace.
- **Smart File Renaming:** Renaming a playlist inside the application automatically locates and updates the corresponding `.txt` file on your hard drive simultaneously.
- **Testing Dataset Included:** I left a built-in test dataset file called `test.txt` in the root directory for you to test out some features right away!

---

## 🛠️ Data Structures Engineered From Scratch

### 1. Doubly Linked List (`Playlist` Class)
The linear core of each playlist is managed via a custom Doubly Linked List. Each node (`songNodes`) holds a `Song` instance along with raw `next` and `prev` pointers.
- **Why it matters:** Allows $O(1)$ insertions at the tail and $O(1)$ node-to-node forward/backward structural navigation without full-list traversals.
- **Memory Security:** Fully compliant with the **Rule of Three**; includes custom deep-copy constructors, copy assignment operators (`operator=`), and robust destructors to guarantee manual heap allocation cleanup and prevent memory leaks.

### 2. Singly Linked Stack (`HistoryStack` Class)
Manages the user's temporal listening timeline using a Last-In, First-Out (LIFO) stack model.
- **Why it matters:** Every time a track transitions forward, the old track node is pushed onto the stack. Selecting "Backtrack" pops the top element, allowing a seamless chronological audit trail of user sessions regardless of the playlist's physical order.

### 3. Custom Association Matrix (`PlaylistPair` Struct Vector)
Simulates a localized dictionary/lookup map structure by pairing descriptive metadata string keys (`playlistName`) directly to individual standalone `Playlist` objects.
- **Why it matters:** Serves as a clear stepping stone toward understanding hashing mechanics, grouping disjointed dataset layers together cleanly inside the runtime manager context. (Which is something I will come back to later once I fully understand it! :D )

---

## 💡 What I Learned & Key Takeaways

- **Low-Level Pointer Manipulation & Debugging:** Building custom doubly linked nodes taught me how to map out memory explicitly. Although initially frustrating, I learned how to track down complex uninitialized pointer errors that cause silent segmentation fault crashes.
- **The Rule of Three & Memory Leaks:** I discovered firsthand the dangers of passive "shallow copying" where two objects accidentally point to the exact same heap memory block. Implementing my own deep-copy constructors, custom assignment operators (`operator=`), and destructors solidified my understanding of resource management and manual heap cleanup.
- **Modular Programming & Code Decoupling:** By avoiding putting all my code into `main()`, I learned how to separate the user interface layer from the backend data engine logic. This modular design made adding features—like the persistent text file handler—clean and simple to execute.
- **State Management & Synchronization:** Building the file handling synchronization taught me how to smoothly sync temporary program memory (RAM) with physical hard drive updates, ensuring that renaming a playlist updates both environments safely and simultaneously.

---

## 📂 Project Structure (Modular Programming >_<)

```text
├── musicplayer.cpp        # Main driver file containing the application UI loop
├── playbackmanager.h/.cpp # Controls active player states, queues, and backtracking
├── playlist.h/.cpp        # Custom Doubly Linked List layout managing tracks
├── songnodes.h            # Structural node shell defining raw next/prev hooks
├── songs.h/.cpp           # Data model encapsulation containing song metadata
├── filehandler.h/.cpp     # File I/O stream utility for reading/writing pipes
└── test.txt               # 15-track sample testing playlist dataset