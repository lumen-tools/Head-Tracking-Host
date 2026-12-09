## What's new in 3.0.2

- **The volume is right from the start.** With *Volume keys control output* on, the headphones now take the system volume as soon as the app starts (or loads a save state). Before, the system volume was set to the headphones' volume instead, which could start too quietly and only matched after a volume key was pressed. Switching the option on by hand still starts from the headphones' volume, so nothing gets louder. The soft two-second fade-in at start stays.

## Also in this version (from 3.0.1)

- **A device that is connected later comes back with its own buffer size and sample rate.** Before, while the save state's device was not connected (VSH Direct), the setup switched to 256 samples and 48 kHz and stayed there after connecting it. Now buffer size, sample rate and channels stay exactly as in the save state, and the save state no longer shows unsaved changes because of it.
