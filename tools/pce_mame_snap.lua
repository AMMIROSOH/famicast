-- MAME autoboot script for tools/pce_boot.py: snapshots frame PCE_SNAP_FRAME
-- (default 1200) and exits.
--   mame pce|tg16 -cart GAME.pce -snapshot_directory DIR -snapname s
--        -autoboot_script pce_mame_snap.lua -video none -sound none -nothrottle
-- frame_number() is one behind the frames completed.
if not pce_snap_registered then
  pce_snap_registered = true
  local target = tonumber(os.getenv("PCE_SNAP_FRAME") or "1200")
  emu.register_frame_done(function()
    if manager.machine.screens[":screen"]:frame_number() + 1 == target then
      manager.machine.video:snapshot()
      manager.machine:exit()
    end
  end)
end
