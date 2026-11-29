-- MAME autoboot script for tools/neogeo_boot.py --mame: snapshots frame
-- NEOGEO_SNAP_FRAME (default 1184, the probe's 20 seconds) and exits.
--   mame SET -rompath ROMS -snapshot_directory SNAPS -autoboot_script neogeo_mame_snap.lua
--        -nvram_directory EMPTY/SET -video none -sound none -nothrottle -skip_gameinfo
-- An empty NVRAM folder per set matters: the BIOS tests backup RAM only when it
-- holds no saved data, as on our power-on, and that test takes about a second.
-- MAME sets the calendar from the host clock, and games read it, so the start
-- time goes in SNAPS/SET/rtc.txt for the probe to give neogeo_headless.
-- MAME runs this script again after each reset (games reset themselves by the
-- watchdog), so it registers once and counts the screen's frames, which a reset
-- does not restart; frame_number() is one behind the frames completed.
if not neogeo_snap_registered then
  neogeo_snap_registered = true
  local target = tonumber(os.getenv("NEOGEO_SNAP_FRAME") or "1184")
  local started = os.date("%Y-%m-%d %H:%M:%S %w")
  emu.register_frame_done(function()
    if manager.machine.screens[":screen"]:frame_number() + 1 == target then
      manager.machine.video:snapshot()
      local dir = manager.options.entries["snapshot_directory"]:value() .. "/" .. emu.romname()
      local file = io.open(dir .. "/rtc.txt", "w")
      if file then
        file:write(started, "\n")
        file:close()
      end
      manager.machine:exit()
    end
  end)
end
