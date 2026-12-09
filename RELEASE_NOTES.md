## What's new in 3.0.4

- **The \* for unsaved changes only shows when something really changed.** Before, it often stayed after switching something on and off again (e.g. *Speaker simulation*), although everything was as saved. Two causes, both fixed for every setting:
  - A setting that was still at its standard value had no entry in the save state yet; switching it added the entry, which counted as a change. Now the settings are compared as they act, so on → off (or back) is no change.
  - Plugins report changes they make by themselves, e.g. when they process audio again after *Speaker simulation* was off or the device was reopened. Now such a report only counts if the plugin's state really differs from the saved one.

## Also in this version (from 3.0.3)

- **Unplugging the device no longer changes the plugin's buffer size.** When the save state's device (VSH Direct) was unplugged – or missing at start – the app briefly opened the system's default device before waiting for the chosen one. The plugin got that device's buffer size (e.g. 256 instead of 512) and kept it, and the save state could show unsaved changes. Now no other device is opened at all while waiting: the plugin keeps the save state's buffer size and sample rate, and gets them again when the device is connected.

## Also in this version (from 3.0.2)

- **The volume is right from the start.** With *Volume keys control output* on, the app sometimes started too quietly and only got the right volume once a volume key was pressed. The cause: the headphones are set to the system volume, and if the first attempt right after start failed (device not ready yet), it was only repeated at the next volume key – until then the volume was turned down twice. Now the headphones are kept at the system volume all the time, so it is right within a moment of starting. At start the headphones take the system volume; switching the option on by hand still starts from the headphones' volume, so nothing gets louder. The soft two-second fade-in at start stays.

## Also in this version (from 3.0.1)

- **A device that is connected later comes back with its own buffer size and sample rate.** Before, while the save state's device was not connected (VSH Direct), the setup switched to 256 samples and 48 kHz and stayed there after connecting it. Now buffer size, sample rate and channels stay exactly as in the save state, and the save state no longer shows unsaved changes because of it.
