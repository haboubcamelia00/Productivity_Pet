# Productivity Pet

Productivity Pet is a desktop game that pairs a bunny with a focus timer and a to-do list. Earn tokens by finishing tasks and focus sessions, then take a break in the garden.

| Home | Pomodoro timer | Garden walk |
| :---: | :---: | :---: |
| <img src="docs/screenshots/home.png" width="230" alt="A bunny in its room, with shortcuts for the timer, to-do list, shop, and pet care"> | <img src="docs/screenshots/pomodoro.png" width="230" alt="Pomodoro setup screen with hours and minutes fields and Start and Reset buttons"> | <img src="docs/screenshots/garden.png" width="230" alt="A bunny in the garden with three difficulty buttons, a Jump button, and a progress bar"> |

## How to play

- **Focus:** Open the timer, enter hours and minutes, and click **Start**. Finish the session to earn tokens.
- **Tasks:** Open the clipboard, type a task, and press **Enter** to add it. Check it off to earn tokens.
- **Pet care:** Use the carrot and moon icons to feed your bunny or put it to sleep. Open the shirt icon to change its look, or visit the shop to spend tokens.
- **Garden:** Click the outdoor icon and choose **Easy**, **Medium**, or **Hard**. Press **Space** or click **Jump** to jump.

Press **Esc** to close the active game window.

## Build and run

Clone the repository and install the development files for SDL3, SDL3_image, and SDL3_ttf using your platform's package manager or SDK.

```sh
git clone https://github.com/haboubcamelia00/Productivity_Pet.git
cd Productivity_Pet
```

If you have Bash, GCC, and `pkg-config` (or `pkgconf`), the included script builds and launches the game:

```sh
bash run.sh
```

For another toolchain, compile the C sources listed in [run.sh](run.sh), link against SDL3, SDL3_image, and SDL3_ttf, and run the resulting executable from the repository folder. Keep `images/` and `sons/` there so the game can load its graphics and sound.
