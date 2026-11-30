"""Make core/frontend/font/Roboto-Menu.ttf, the window menu's font: Roboto
(SIL Open Font License, core/frontend/font/OFL.txt) at Medium weight, cut to
the 95 printable ASCII characters (20 KB, not 488). Needs fontTools
(pip install fonttools). Usage: python tools/menu_font.py ROBOTO_TTF
where ROBOTO_TTF is Google Fonts' ofl/roboto/Roboto[wdth,wght].ttf."""
import sys
from pathlib import Path

from fontTools import subset
from fontTools.ttLib import TTFont
from fontTools.varLib import instancer

OUT = Path(__file__).resolve().parent.parent / "core" / "frontend" / "font" / "Roboto-Menu.ttf"


def main():
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    font = instancer.instantiateVariableFont(TTFont(sys.argv[1]), {"wght": 500, "wdth": 100})
    options = subset.Options()
    options.layout_features = ["kern"]
    options.name_IDs = ["*"]  # the copyright and licence names stay
    cut = subset.Subsetter(options)
    cut.populate(unicodes=range(0x20, 0x7F))
    cut.subset(font)
    font.save(OUT)
    print(OUT, OUT.stat().st_size, "bytes")


if __name__ == "__main__":
    main()
