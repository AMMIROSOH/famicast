-- MAME autoboot script for tools/neogeo_boot.py --mame: snapshots frame
-- NEOGEO_SNAP_FRAME (default 1184, the probe's 20 seconds) and exits.
--   mame SET -rompath ROMS -snapshot_directory SNAPS -autoboot_script neogeo_mame_snap.lua
--        -video none -sound none -nothrottle -skip_gameinfo
local target = tonumber(os.getenv("NEOGEO_SNAP_FRAME") or "1184")
local frame = 0
emu.register_frame_done(function()
  frame = frame + 1
  if frame == target then
    manager.machine.video:snapshot()
    manager.machine:exit()
  end
end)
