## What's new in 2.4.5

- **Mac: *Exit* in the menu bar icon's menu now really quits at once** – before, the app only quit after the icon was clicked again. The menu now opens when the mouse button is released, so the menu bar no longer keeps waiting for a click.

## Also in this version (from 2.4.4)

- **Mac: *Exit* in the menu bar icon's menu quits right away** – before, the window opened, the app froze for about 30 seconds and only quit after a click. The window now only opens if there are unsaved changes to ask about.

## And from 2.4.3

- **Windows: opening from the tray brings the window to the very front** – before, it often opened behind other programs.
- **Mac: right-click on the menu bar icon opens a normal macOS menu** (*Open*, *Exit*) instead of the small custom one.

## And from 2.4.2

- **Mac: opening from the menu bar no longer crashes.**
- **Mac: proper menu bar icon** – the logo's shape in the menu bar style (dark or light like the other icons) instead of a black disc.
- **Mac: Start at login in menu bar** – the autostart option now exists on the Mac too.
- **Mac: the option is called *Minimize to menu bar*.**

## And from 2.4.1

- **Tray menu in the Windows look:** right-clicking the tray icon opens a normal Windows menu (*Open* in bold, *Exit*) in the usual Windows size, light or dark like the system's own menus.

## And from 2.4.0

- **Audio settings stay clean:** the chosen output and input always stay selected, whether they are connected or not. No extra marks or hints there; the status line in the main window says everything.
- **System output hint with its own line:** if Windows or macOS plays to another device than the one Head Tracking Host records, the status shows *No sound from …* with its own dot, also together with *Waiting for: …*.

## And from 2.3.1

- **Auto-reconnect audio device** is now on for new save states. If the audio device stops (e.g. when Windows resets the virtual device after you switch the output), the app reopens it after a moment. The switch now reads *(disable when you use FlexASIO)*.
- **Device not connected:** if the save state's device is missing (e.g. headphones not plugged in), the app no longer switches to another device. It shows *Waiting for: …* and opens the device as soon as it is connected. In *Audio settings...* (HTH Direct) the save state's devices stay selected.
- **System output hint (HTH Direct):** if Windows or macOS plays to another device than the one Head Tracking Host records (e.g. Hi-Fi Cable not chosen as output), the status says so: *No sound from …*. Together with a missing device, both are shown.
- **New group GLOBAL:**
  - **Minimize to tray**: the close button hides the app in the system tray (Mac: menu bar).
  - **Start with Windows in tray** (Windows): starts the app with Windows, hidden in the tray.
  - **Exit**: quits the app.
