"""Download public test ROMs into tests/roms/ (git-ignored), checking SHA-256.

Sources and licenses: docs/sources.md. Run: python tests/fetch_test_roms.py
"""
import hashlib
import json
import os
import struct
import urllib.request

ROMS = os.path.join(os.path.dirname(__file__), "roms")

# name -> (sha256, [urls]). First URL is the original host (linked from the
# nesdev wiki "Emulator tests" page); the rest are mirrors with identical bytes.
FILES = {
    "nestest.nes": ("f67d55fd6b3cf0bad1cc85f1df0d739c65b53e79cecb7fea8f77ec0eadab0004", [
        "https://www.qmtpro.com/~nes/misc/nestest.nes",
        "https://raw.githubusercontent.com/christopherpow/nes-test-roms/master/other/nestest.nes"]),
    # hashed with LF line endings: the original has CRLF, the GitHub mirror LF, the same text
    "nestest.log": ("442c4dd5539c7e88b3fd73c7b732a7eadbd22b47c2cd9e58397ef147f64f6f8f", [
        "https://www.qmtpro.com/~nes/misc/nestest.log",
        "https://raw.githubusercontent.com/christopherpow/nes-test-roms/master/other/nestest.log"]),
}
TEXT = {"nestest.log"}  # stored with LF endings


def fetch(name):
    """Return the local path of a test file, downloading it if needed."""
    sha, urls = FILES[name]
    path = os.path.join(ROMS, name)
    if os.path.exists(path):
        with open(path, "rb") as f:
            if hashlib.sha256(f.read()).hexdigest() == sha:
                return path
    os.makedirs(ROMS, exist_ok=True)
    for url in urls:
        try:
            req = urllib.request.Request(url, headers={"User-Agent": "retrocast-tests"})
            data = urllib.request.urlopen(req, timeout=30).read()
        except OSError as e:
            print(f"  {url}: {e}")
            continue
        if name in TEXT:
            data = data.replace(b"\r\n", b"\n")
        if hashlib.sha256(data).hexdigest() != sha:
            print(f"  {url}: hash mismatch, skipped")
            continue
        with open(path, "wb") as f:
            f.write(data)
        return path
    raise RuntimeError(f"could not download {name}")


# SingleStepTests (MIT): 10,000 single-instruction tests per opcode for the NES
# 2A03, with the expected bus access of every cycle. Pinned to a commit.
SST_COMMIT = "b9cfa8b287d2c5087cb49a6b64495b03041edca0"
SST_URL = "https://raw.githubusercontent.com/SingleStepTests/65x02/%s/nes6502/v1/%02x.json"


def _pack_state(st):
    out = struct.pack("<HBBBBBH", st["pc"], st["s"], st["a"], st["x"], st["y"], st["p"], len(st["ram"]))
    return out + b"".join(struct.pack("<HB", a, v) for a, v in st["ram"])


def fetch_sst(opcode):
    """Return the path of the binary form of one SingleStepTests file
    (format: see systems/nes/tests/cpu_tests.c), downloading it if needed."""
    path = os.path.join(ROMS, "sst", "%02x.bin" % opcode)
    if os.path.exists(path):
        return path
    os.makedirs(os.path.dirname(path), exist_ok=True)
    req = urllib.request.Request(SST_URL % (SST_COMMIT, opcode), headers={"User-Agent": "retrocast-tests"})
    tests = json.loads(urllib.request.urlopen(req, timeout=120).read())
    out = [struct.pack("<I", len(tests))]
    for t in tests:
        out.append(_pack_state(t["initial"]) + _pack_state(t["final"]))
        out.append(struct.pack("<H", len(t["cycles"])))
        out += [struct.pack("<HBB", a, v, kind == "write") for a, v, kind in t["cycles"]]
    with open(path + ".tmp", "wb") as f:
        f.write(b"".join(out))
    os.replace(path + ".tmp", path)
    return path


NMOS_DECIMAL_OPCODES = (0x69, 0xE9, 0x6B, 0x67, 0xE7)
NMOS_BUS_OPCODES = (0x00, 0x20, 0x40, 0x6C, 0x91, 0xBD, 0xD0, 0xFE)


def fetch_sst_nmos(opcode):
    """Fetch NMOS 6502 instruction and bus vectors in the shared runner format."""
    path = os.path.join(ROMS, "sst_nmos", "%02x.bin" % opcode)
    if os.path.exists(path):
        return path
    os.makedirs(os.path.dirname(path), exist_ok=True)
    url = "https://raw.githubusercontent.com/SingleStepTests/65x02/%s/6502/v1/%02x.json"
    req = urllib.request.Request(url % (SST_COMMIT, opcode), headers={"User-Agent": "retrocast-tests"})
    vectors = json.loads(urllib.request.urlopen(req, timeout=120).read())
    out = [struct.pack("<I", len(vectors))]
    for vector in vectors:
        out.append(_pack_state(vector["initial"]) + _pack_state(vector["final"]))
        out.append(struct.pack("<H", len(vector["cycles"])))
        out.extend(struct.pack("<HBB", a, v, kind == "write") for a, v, kind in vector["cycles"])
    with open(path + ".tmp", "wb") as f:
        f.write(b"".join(out))
    os.replace(path + ".tmp", path)
    return path


# SingleStepTests sm83 (MIT): 1,000 single-instruction tests per Game Boy
# opcode ("cb 46" for the CB table), with the bus state of every M-cycle.
# Pinned to a commit.
SM83_COMMIT = "f9c30210245dd691661db39f5ace022c465ecc2f"
SM83_URL = "https://raw.githubusercontent.com/SingleStepTests/sm83/%s/v1/%s.json"


def _pack_sm83(st):
    regs = [st[k] for k in ("a", "f", "b", "c", "d", "e", "h", "l")] + [st.get("ime", 0), st.get("ei", 0)]
    out = struct.pack("<HH10BH", st["pc"], st["sp"], *regs, len(st["ram"]))
    return out + b"".join(struct.pack("<HB", a, v) for a, v in st["ram"])


def fetch_sst_sm83(name):
    """Return the path of the binary form of one sm83 file ("00".."ff",
    "cb 00".."cb ff"; format: see cpu/sm83/sm83_tests.c), downloading it."""
    path = os.path.join(ROMS, "sst_sm83", name.replace(" ", "_") + ".bin")
    if os.path.exists(path):
        return path
    os.makedirs(os.path.dirname(path), exist_ok=True)
    req = urllib.request.Request(SM83_URL % (SM83_COMMIT, name.replace(" ", "%20")),
                                 headers={"User-Agent": "retrocast-tests"})
    tests = json.loads(urllib.request.urlopen(req, timeout=120).read())
    kinds = {"---": 0, "r-m": 1, "-wm": 2}
    out = [struct.pack("<I", len(tests))]
    for t in tests:
        out.append(_pack_sm83(t["initial"]) + _pack_sm83(t["final"]))
        out.append(struct.pack("<H", len(t["cycles"])))
        out += [struct.pack("<HBB", a or 0, v or 0, kinds[k]) for a, v, k in t["cycles"]]
    with open(path + ".tmp", "wb") as f:
        f.write(b"".join(out))
    os.replace(path + ".tmp", path)
    return path


# SingleStepTests z80 (MIT): 1,000 single-instruction tests per Z80 opcode
# ("cb 46", "dd 21", "ed b0", "dd cb __ 06": the displacement is random), with
# the bus state of every T-state. Pinned to a commit.
Z80_COMMIT = "ebe1875d48f374bcfd4b505d8eb8ee751568b5f7"
Z80_URL = "https://raw.githubusercontent.com/SingleStepTests/z80/%s/v1/%s.json"
Z80_MAGIC = b"Z80S"  # the first converter dropped the cycles and had no magic: such files are fetched again
# The 1,604 files of v1 (listed from the repository tree at the pinned commit): every
# unprefixed opcode but the four prefixes, the CB table, DD and FD (the same 252), ED 40-7F
# and the sixteen block instructions, DD CB and FD CB (one file per opcode, d random).
Z80_FILES = (["%02x" % i for i in range(256) if i not in (0xCB, 0xDD, 0xED, 0xFD)]
             + ["cb %02x" % i for i in range(256)]
             + ["%s %02x" % (p, i) for p in ("dd", "fd") for i in range(256) if i not in (0xCB, 0xDD, 0xED, 0xFD)]
             + ["ed %02x" % i for i in range(0x40, 0x80)]
             + ["ed %02x" % i for i in (0xA0, 0xA1, 0xA2, 0xA3, 0xA8, 0xA9, 0xAA, 0xAB,
                                        0xB0, 0xB1, 0xB2, 0xB3, 0xB8, 0xB9, 0xBA, 0xBB)]
             + ["%s cb __ %02x" % (p, i) for p in ("dd", "fd") for i in range(256)])


def _pack_z80(st):
    out = struct.pack("<3H8B6H8BH", st["pc"], st["sp"], st["wz"],
                      *[st[k] for k in ("a", "f", "b", "c", "d", "e", "h", "l")],
                      st["ix"], st["iy"], st["af_"], st["bc_"], st["de_"], st["hl_"],
                      *[st[k] for k in ("i", "r", "im", "p", "q", "iff1", "iff2", "ei")], len(st["ram"]))
    return out + b"".join(struct.pack("<HB", a, v) for a, v in st["ram"])


def fetch_sst_z80(name):
    """Return the path of the binary form of one z80 file (names in Z80_FILES;
    format: see cpu/z80/z80_tests.c), downloading it. Initial and final state,
    RAM, the port accesses and the bus state of every T-state are kept."""
    path = os.path.join(ROMS, "sst_z80", name.replace(" ", "_") + ".bin")
    if os.path.exists(path):
        with open(path, "rb") as f:
            if f.read(len(Z80_MAGIC)) == Z80_MAGIC:
                return path
    os.makedirs(os.path.dirname(path), exist_ok=True)
    req = urllib.request.Request(Z80_URL % (Z80_COMMIT, name.replace(" ", "%20")),
                                 headers={"User-Agent": "retrocast-tests"})
    tests = json.loads(urllib.request.urlopen(req, timeout=120).read())
    out = [Z80_MAGIC, struct.pack("<I", len(tests))]
    for t in tests:
        label = t["name"].encode()
        out.append(struct.pack("<B", len(label)) + label)
        out.append(_pack_z80(t["initial"]) + _pack_z80(t["final"]))
        ports = t.get("ports", [])
        out.append(struct.pack("<H", len(ports)))
        out += [struct.pack("<HBB", a, v, k == "w") for a, v, k in ports]
        out.append(struct.pack("<H", len(t["cycles"])))
        # pins "rwmi" (read, write, memory, io) as a bit mask; no data (None) as -1
        out += [struct.pack("<HhB", a, -1 if v is None else v, sum(1 << i for i, c in enumerate(pins) if c != "-"))
                for a, v, pins in t["cycles"]]
    with open(path + ".tmp", "wb") as f:
        f.write(b"".join(out))
    os.replace(path + ".tmp", path)
    return path


# SingleStepTests m68000 (MIT): 2,500 single-instruction tests per family,
# generated from MAME's microcoded 68000, with every bus transaction and idle
# span, its clocks, function code, UDS/LDS and the aborted accesses of an
# address error. Pinned to a commit; decoded from the documented .json.bin
# layout (decode.py in that repo) into the form cpu/m68k/m68k_tests.c reads.
M68K_COMMIT = "64b253116a3de04aaac4346c43680960dc9b67e5"
M68K_URL = "https://raw.githubusercontent.com/SingleStepTests/m68000/%s/v1/%s.json.bin"
M68K_FILES = """ABCD ADD.b ADD.l ADD.w ADDA.l ADDA.w ADDX.b ADDX.l ADDX.w AND.b AND.l
AND.w ANDItoCCR ANDItoSR ASL.b ASL.l ASL.w ASR.b ASR.l ASR.w BCHG BCLR BSET BSR BTST Bcc
CHK CLR.b CLR.l CLR.w CMP.b CMP.l CMP.w CMPA.l CMPA.w DBcc DIVS DIVU EOR.b EOR.l EOR.w
EORItoCCR EORItoSR EXG EXT.l EXT.w ILLEGAL_LINEA ILLEGAL_LINEF JMP JSR LEA LINK LSL.b
LSL.l LSL.w LSR.b LSR.l LSR.w MOVE.b MOVE.l MOVE.q MOVE.w MOVEA.l MOVEA.w MOVEM.l MOVEM.w
MOVEP.l MOVEP.w MOVEfromSR MOVEfromUSP MOVEtoCCR MOVEtoSR MOVEtoUSP MULS MULU NBCD NEG.b
NEG.l NEG.w NEGX.b NEGX.l NEGX.w NOP NOT.b NOT.l NOT.w OR.b OR.l OR.w ORItoCCR ORItoSR PEA
RESET ROL.b ROL.l ROL.w ROR.b ROR.l ROR.w ROXL.b ROXL.l ROXL.w ROXR.b ROXR.l ROXR.w RTE
RTR RTS SBCD STOP SUB.b SUB.l SUB.w SUBA.l SUBA.w SUBX.b SUBX.l SUBX.w SWAP Scc TAS TRAP
TRAPV TST.b TST.l TST.w UNLINK""".split()


def _m68k_state(b, p):
    """One state record -> (p, packed): 19 registers, the two prefetch words,
    RAM as (address, byte) pairs."""
    _, magic = struct.unpack_from("<II", b, p)
    assert magic == 0x01234567, hex(magic)
    regs = struct.unpack_from("<19I", b, p + 8)
    pf = struct.unpack_from("<2I", b, p + 84)
    n, = struct.unpack_from("<I", b, p + 92)
    p += 96
    ram = []
    for _ in range(n):
        addr, word = struct.unpack_from("<IH", b, p)
        p += 6
        ram += [struct.pack("<IB", addr, word >> 8), struct.pack("<IB", addr | 1, word & 0xFF)]
    return p, struct.pack("<19I2H I", *regs, pf[0] & 0xFFFF, pf[1] & 0xFFFF, len(ram)) + b"".join(ram)


def fetch_sst_m68k(name):
    """Return the path of the binary form of one m68000 family ("ADD.b", ...;
    format: cpu/m68k/m68k_tests.c), downloading it."""
    path = os.path.join(ROMS, "sst_m68000", name + ".bin")
    if os.path.exists(path):
        return path
    os.makedirs(os.path.dirname(path), exist_ok=True)
    req = urllib.request.Request(M68K_URL % (M68K_COMMIT, name), headers={"User-Agent": "retrocast-tests"})
    b = urllib.request.urlopen(req, timeout=300).read()
    magic, count = struct.unpack_from("<II", b, 0)
    assert magic == 0x1A3F5D71, hex(magic)
    p, out = 8, [struct.pack("<I", count)]
    for _ in range(count):
        assert struct.unpack_from("<II", b, p)[1] == 0xABC12367
        assert struct.unpack_from("<II", b, p + 8)[1] == 0x89ABCDEF
        p += 16 + 4 + struct.unpack_from("<I", b, p + 16)[0]  # the test's name: not kept
        p, initial = _m68k_state(b, p)
        p, final = _m68k_state(b, p)
        assert struct.unpack_from("<II", b, p)[1] == 0x456789AB
        length, ntx = struct.unpack_from("<II", b, p + 8)
        p += 16
        tx = []
        for _ in range(ntx):
            kind, clocks = struct.unpack_from("<BI", b, p)
            p += 5
            fc = addr = data = uds = lds = 0
            if kind:
                fc, addr, data, uds, lds = struct.unpack_from("<5I", b, p)
                p += 20
            tx.append(struct.pack("<BHBIHBB", kind, clocks, fc, addr & 0xFFFFFF, data & 0xFFFF, uds, lds))
        out.append(initial + final + struct.pack("<II", length, ntx) + b"".join(tx))
    with open(path + ".tmp", "wb") as f:
        f.write(b"".join(out))
    os.replace(path + ".tmp", path)
    return path


# SingleStepTests huc6280 (MIT): 2,500 single-instruction tests per HuC6280
# opcode, generated from Mesen2, with every cycle's bus access. Pinned to a
# commit; kept in the corpus' own .json.bin form (cpu/huc6280/huc6280_tests.c).
HUC6280_COMMIT = "4ce378e04e243437e6f74dfe76c3cb7c70e45bf1"
HUC6280_URL = "https://raw.githubusercontent.com/SingleStepTests/huc6280/%s/v1/%02x.json.bin"


def fetch_sst_huc6280(op):
    """Return the path of one opcode's tests (0-255), downloading them."""
    path = os.path.join(ROMS, "sst_huc6280", "%02x.bin" % op)
    if os.path.exists(path):
        return path
    os.makedirs(os.path.dirname(path), exist_ok=True)
    req = urllib.request.Request(HUC6280_URL % (HUC6280_COMMIT, op), headers={"User-Agent": "retrocast-tests"})
    data = urllib.request.urlopen(req, timeout=300).read()
    if struct.unpack_from("<I", data, 0)[0] != 2500:
        raise RuntimeError("huc6280 %02x: not 2,500 tests" % op)
    with open(path + ".tmp", "wb") as f:
        f.write(data)
    os.replace(path + ".tmp", path)
    return path


GB_ROMS_URL = "https://github.com/c-sp/game-boy-test-roms/releases/download/v7.0/game-boy-test-roms-v7.0.zip"
GB_ROMS_SHA = "b9a9d7a1075aa35a3d07c07c34974048672d8520dca9e07a50178f5860c3832c"


def fetch_gb_test_roms():
    """Return the folder with the c-sp/game-boy-test-roms collection (v7.0:
    blargg, mooneye, ...), downloading and unpacking the zip if needed."""
    import zipfile
    base = os.path.join(ROMS, "gb")
    done = os.path.join(base, ".v7.0")
    if os.path.exists(done):
        return base
    os.makedirs(base, exist_ok=True)
    req = urllib.request.Request(GB_ROMS_URL, headers={"User-Agent": "retrocast-tests"})
    data = urllib.request.urlopen(req, timeout=120).read()
    if hashlib.sha256(data).hexdigest() != GB_ROMS_SHA:
        raise RuntimeError("game-boy-test-roms zip: hash mismatch")
    zip_path = os.path.join(base, "game-boy-test-roms.zip")
    with open(zip_path, "wb") as f:
        f.write(data)
    with zipfile.ZipFile(zip_path) as z:
        for name in z.namelist():  # stay inside base
            if os.path.isabs(name) or ".." in name.split("/"):
                raise RuntimeError("game-boy-test-roms zip: unsafe path " + name)
        z.extractall(base)
    os.remove(zip_path)
    open(done, "w").close()
    return base


SM83_UNUSED ={0xCB, 0xD3, 0xDB, 0xDD, 0xE3, 0xE4, 0xEB, 0xEC, 0xED, 0xF4, 0xFC, 0xFD}  # no file
SM83_FILES = ["%02x" % i for i in range(256) if i not in SM83_UNUSED] + ["cb %02x" % i for i in range(256)]


# blargg and other test ROMs from the christopherpow/nes-test-roms mirror,
# pinned to a commit (raw files at a commit cannot change).
NTR_COMMIT = "95d8f621ae55cee0d09b91519a8989ae0e64753b"
NTR_URL = "https://raw.githubusercontent.com/christopherpow/nes-test-roms/%s/%s"
# path -> how the ROM reports: "6000" (text + code at $6000), or the zero-page
# address of its result code ("f8", "f0"; 1 = pass, checked against the screen)
NTR_FILES = {
    **{f"ppu_vbl_nmi/rom_singles/{n}.nes": "6000" for n in (
        "01-vbl_basics", "02-vbl_set_time", "03-vbl_clear_time", "04-nmi_control", "05-nmi_timing",
        "06-suppression", "07-nmi_on_timing", "08-nmi_off_timing", "09-even_odd_frames",
        "10-even_odd_timing")},
    **{f"instr_test-v5/rom_singles/{n}.nes": "6000" for n in (
        "01-basics", "02-implied", "03-immediate", "04-zero_page", "05-zp_xy", "06-absolute",
        "07-abs_xy", "08-ind_x", "09-ind_y", "10-branches", "11-stack", "12-jmp_jsr", "13-rts",
        "14-rti", "15-brk", "16-special")},
    **{f"apu_test/rom_singles/{n}.nes": "6000" for n in (
        "1-len_ctr", "2-len_table", "3-irq_flag", "4-jitter", "5-len_timing", "6-irq_flag_timing",
        "7-dmc_basics", "8-dmc_rates")},
    **{f"apu_reset/{n}.nes": "6000" for n in (
        "4015_cleared", "4017_timing", "4017_written", "irq_flag_cleared", "len_ctrs_enabled",
        "works_immediately")},
    **{f"cpu_interrupts_v2/rom_singles/{n}.nes": "6000" for n in (
        "1-cli_latency", "2-nmi_and_brk", "3-nmi_and_irq", "4-irq_and_dma", "5-branch_delays_irq")},
    **{f"blargg_apu_2005.07.30/{n}.nes": "f0" for n in (
        "01.len_ctr", "02.len_table", "03.irq_flag", "04.clock_jitter", "05.len_timing_mode0",
        "06.len_timing_mode1", "07.irq_flag_timing", "08.irq_timing", "09.reset_timing",
        "10.len_halt_timing", "11.len_reload_timing")},
    "cpu_dummy_writes/cpu_dummy_writes_oam.nes": "6000",
    "cpu_dummy_writes/cpu_dummy_writes_ppumem.nes": "6000",
    # these print only to the screen: "text:" = one of these strings must show
    # (expected outputs from the test sources' comments)
    "dmc_dma_during_read4/dma_2007_read.nes": "text:159A7A8F|5E3DF9C4",
    "dmc_dma_during_read4/dma_2007_write.nes": "text:Passed",
    "dmc_dma_during_read4/dma_4016_read.nes": "text:Passed",
    "dmc_dma_during_read4/double_2007_read.nes": "text:85CFD627|F018C287|440EF923|E52F41A5",
    "dmc_dma_during_read4/read_write_2007.nes": "text:Passed",
    "sprdma_and_dmc_dma/sprdma_and_dmc_dma.nes": "6000",
    "sprdma_and_dmc_dma/sprdma_and_dmc_dma_512.nes": "6000",
    "ppu_open_bus/ppu_open_bus.nes": "6000",
    **{f"mmc3_test_2/rom_singles/{n}.nes": "6000" for n in (
        "1-clocking", "2-details", "3-A12_clocking", "4-scanline_timing", "5-MMC3", "6-MMC3_alt")},
    "ppu_read_buffer/test_ppu_read_buffer.nes": "6000",
    "oam_read/oam_read.nes": "6000",
    "oam_stress/oam_stress.nes": "6000",
    **{f"blargg_ppu_tests_2005.09.15b/{n}.nes": "f0" for n in (
        "palette_ram", "sprite_ram", "vbl_clear_time", "vram_access")},
    **{f"sprite_hit_tests_2005.10.05/{n}.nes": "f8" for n in (
        "01.basics", "02.alignment", "03.corners", "04.flip", "05.left_clip", "06.right_edge",
        "07.screen_bottom", "08.double_height", "09.timing_basics", "10.timing_order",
        "11.edge_timing")},
    **{f"sprite_overflow_tests/{n}.nes": "f8" for n in (
        "1.Basics", "2.Details", "3.Timing", "4.Obscure", "5.Emulator")},
    **{f"vbl_nmi_timing/{n}.nes": "f8" for n in (
        "1.frame_basics", "2.vbl_timing", "3.even_odd_frames", "4.vbl_clear_timing")},
}


def fetch_ntr(path):
    """Return the local path of a test ROM from the pinned mirror."""
    local = os.path.join(ROMS, "ntr", *path.split("/"))
    if not os.path.exists(local):
        os.makedirs(os.path.dirname(local), exist_ok=True)
        req = urllib.request.Request(NTR_URL % (NTR_COMMIT, path), headers={"User-Agent": "retrocast-tests"})
        data = urllib.request.urlopen(req, timeout=60).read()
        with open(local + ".tmp", "wb") as f:
            f.write(data)
        os.replace(local + ".tmp", local)
    return local


if __name__ == "__main__":
    import sys
    for n in FILES:
        print(n, "->", fetch(n))
    for p in NTR_FILES:
        print(p, "->", fetch_ntr(p))
    print("game-boy-test-roms ->", fetch_gb_test_roms())
    if "--sst" in sys.argv:  # ~1 GB download, ~150 MB on disk after conversion
        from concurrent.futures import ThreadPoolExecutor
        with ThreadPoolExecutor(8) as ex:
            for p in ex.map(fetch_sst, range(256)):
                print(p)
            for p in ex.map(fetch_sst_nmos, NMOS_DECIMAL_OPCODES + NMOS_BUS_OPCODES):
                print(p)
    if "--sst-sm83" in sys.argv:  # Game Boy CPU: ~150 MB download, ~20 MB on disk
        from concurrent.futures import ThreadPoolExecutor
        with ThreadPoolExecutor(8) as ex:
            for p in ex.map(fetch_sst_sm83, SM83_FILES):
                print(p)

    if "--sst-z80" in sys.argv:  # Z80: ~1.2 GB download, ~120 MB on disk
        from concurrent.futures import ThreadPoolExecutor
        with ThreadPoolExecutor(8) as ex:
            for p in ex.map(fetch_sst_z80, Z80_FILES):
                print(p)
    if "--sst-m68k" in sys.argv:  # 68000 CPU: ~400 MB download, ~1 GB on disk
        from concurrent.futures import ThreadPoolExecutor
        with ThreadPoolExecutor(8) as ex:
            for p in ex.map(fetch_sst_m68k, M68K_FILES):
                print(p)
    if "--sst-huc6280" in sys.argv:  # PC Engine CPU: ~180 MB, kept as downloaded
        from concurrent.futures import ThreadPoolExecutor
        with ThreadPoolExecutor(8) as ex:
            for p in ex.map(fetch_sst_huc6280, range(256)):
                print(p)
