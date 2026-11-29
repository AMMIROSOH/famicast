import sys
import tempfile
import unittest
import zipfile
import zlib
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from cps2_rom_audit import audit, read_table  # noqa: E402
from mame_table import generate, render  # noqa: E402
from neogeo_rom_audit import TABLE, bios_report  # noqa: E402

SOURCE = r'''
#define LOAD_BIOS(bios,name,offset,length,hash) \
	ROMX_LOAD(name, offset, length, hash, ROM_GROUPWORD | ROM_REVERSE | ROM_BIOS(bios))
#define SYSTEM(x) \
	ROM_REGION16_BE( 0x100, "mainbios", 0 ) \
	ROM_SYSTEM_BIOS( x+0, "one", "One" ) \
	LOAD_BIOS( x+0, "one.rom", 0x00, 0x80, CRC(11111111) SHA1(1111111111111111111111111111111111111111) ) \
	ROM_SYSTEM_BIOS( x+1, "two", "Two" ) \
	LOAD_BIOS( x+1, "two.rom", 0x00, 0x80, CRC(22222222) SHA1(2222222222222222222222222222222222222222) )

ROM_START( base )
	SYSTEM(0)
ROM_END
#define rom_alias rom_base

ROM_START( game )
	SYSTEM(0)
	ROM_DEFAULT_BIOS( "two" )
	ROM_REGION( 0x40, "cslot1:audiocpu", ROMREGION_ERASEFF ) // comment
	ROM_LOAD( "m1.m1", 0x00, 0x10, CRC(33333333) SHA1(3333333333333333333333333333333333333333) )
	ROM_RELOAD(       0x10, 0x10 )
	ROM_COPY( "cslot1:audiocpu", 0x00, 0x20, 0x10 )
	ROM_REGION( 0x40, "cslot1:maincpu", ROMREGION_BE | ROMREGION_16BIT )
	ROM_LOAD32_WORD_SWAP( "p1.p1", 0x00, 0x10, CRC(44444444) SHA1 (4444444444444444444444444444444444444444) )
ROM_END

CONS( 1990, base,  0,    0, mv6f, neogeo, state, empty_init, "SNK", "Base", MACHINE_IS_BIOS_ROOT )
CONS( 1990, alias, base, 0, mv4f, neogeo, state, empty_init, "SNK", "Alias", 0 )
GAME( 1991, game,  base, neobase, neogeo, state, empty_init, ROT0, "SNK", "Game", 0 )
'''


class TestMameTable(unittest.TestCase):
    def test_neogeo_statements(self):
        games = generate(SOURCE, "test")["games"]
        self.assertEqual(games["alias"]["regions"], games["base"]["regions"])
        game = games["game"]
        self.assertEqual((game["bios"], game["bios_default"]), (["one", "two"], 2))
        self.assertEqual([chip["bios"] for chip in game["regions"]["mainbios"]["entries"]], [1, 2])
        self.assertEqual(game["regions"]["mainbios"]["entries"][0]["mode"], "SWAP16")
        audio = game["regions"]["cslot1:audiocpu"]
        self.assertEqual(audio["erase"], 255)
        self.assertEqual([entry.get("parts", [{}])[0].get("offset") for entry in audio["entries"]], [0, 0x10, None])
        self.assertEqual(audio["entries"][2], {"copy": "cslot1:audiocpu", "source": 0, "offset": 0x20, "size": 0x10})
        self.assertEqual(game["regions"]["cslot1:maincpu"]["entries"][0]["mode"], "SWAP32")

    def test_render_round_trip(self):
        with tempfile.TemporaryDirectory() as temp:
            path = Path(temp) / "games.c"
            path.write_text(render(generate(SOURCE, "test"), "neogeo", "test.cpp"), encoding="utf-8")
            games = read_table(path, "neogeo")
        self.assertEqual(games["game"]["bios"], ["one", "two"])
        self.assertEqual(games["game"]["bios_default"], 2)
        self.assertEqual(games["game"]["bios_chips"][2], {("mainbios", "two.rom", (128, "22222222"))})
        self.assertIn(("cslot1:maincpu", "p1.p1", (16, "44444444")), games["game"]["chips"])
        self.assertEqual(path.name, "games.c")


class TestNeogeoRomAudit(unittest.TestCase):
    def test_compiled_table(self):
        games = read_table(TABLE, "neogeo")
        self.assertEqual(len(games), 289)
        self.assertEqual(games["mslug"]["parent"], "neogeo")
        self.assertEqual(games["neogeo"]["bios"][games["neogeo"]["bios_default"] - 1], "euro")
        self.assertEqual(len(games["neogeo"]["bios"]), 31)
        self.assertIn(("cslot1:maincpu", "201-p1.p1", (2097152, "08d8daa5")), games["mslug"]["chips"])

    def test_default_bios_required(self):
        chip, bios = b"cart", b"bios"
        key = lambda data: (len(data), f"{zlib.crc32(data):08x}")
        games = {
            "neogeo": {"parent": None, "chips": set(), "bios": ["euro", "us"], "bios_default": 1,
                       "bios_chips": {1: {("mainbios", "sp-s2.sp1", key(bios))},
                                      2: {("mainbios", "sp-u2.sp1", (4, "00000000"))}}},
            "game": {"parent": "neogeo", "chips": {("cslot1:maincpu", "p1", key(chip))},
                     "bios": [], "bios_default": 0, "bios_chips": {}},
        }
        with tempfile.TemporaryDirectory() as temp:
            folder = Path(temp)
            with zipfile.ZipFile(folder / "game.zip", "w") as archive:
                archive.writestr("p1", chip)
            results, locations, _ = audit(games, folder, ["neogeo", "game"], True, extra=())
            self.assertEqual(results["game"], ("complete", []))
            self.assertEqual(results["neogeo"][0], "absent")
            with zipfile.ZipFile(folder / "neogeo.zip", "w") as archive:
                archive.writestr("sp-s2.sp1", bios)
            results, locations, _ = audit(games, folder, ["neogeo", "game"], True, extra=())
            self.assertEqual(results["neogeo"], ("complete", []))
            self.assertEqual(bios_report(games, locations, "neogeo"), (["euro"], "euro"))


if __name__ == "__main__":
    unittest.main()
