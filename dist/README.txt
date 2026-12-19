SkyrimFPS 0.1 - 120 FPS for Skyrim Anniversary/Special Edition, no SKSE needed
Checked against game version 1.7.104.0.

INSTALL
  Copy dinput8.dll and SkyrimFPS.ini into the folder that contains SkyrimSE.exe.
  Start the game as usual. No changes to Skyrim.ini or SkyrimPrefs.ini are needed.

UNINSTALL
  Delete dinput8.dll, SkyrimFPS.ini and SkyrimFPS.log from that folder.

SETTINGS (SkyrimFPS.ini, read when the game starts)
  FPSLimit=120   highest frame rate, 0 = no limit
  VSync=0        1 = keep the game's own VSync

DID IT LOAD?
  SkyrimFPS.log appears in the same folder. It should contain a line starting with ACTIVE.
  DISABLED means the DLL did not recognise the game and left the frame rate alone.

REPORTING A BUG
  1. Set FPSLimit=60, restart, and try the same thing again. If it still happens, the
     high frame rate is probably not the cause.
  2. Send: what happened and where, whether it also happens at 60, and SkyrimFPS.log.
     The log is replaced each time the game starts, so copy it before restarting.

WORTH TESTING
  Loose objects when entering a room, carrying/dropping items, ragdolls, horses, carts,
  doors, swimming, mouse look (up/down against left/right), lockpicking, the world map,
  slow motion (kill cams, Slow Time), loading screens, alt-tabbing.

KNOWN LIMITS
  Only physics is corrected. Other things tied to the frame rate, such as some menu or
  camera speeds, may still feel different.
