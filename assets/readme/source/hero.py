import sys
lang = sys.argv[1]  # en | zh | ru   usage: python3 hero.py en ../hero.svg
out = sys.argv[2]
INK="#16161A"; EYE="#CAF240"; CAP="#F4F2EA"; ORG="#F6B027"; BEZ="#1E1E22"
SANS="-apple-system, BlinkMacSystemFont, 'Segoe UI', 'PingFang SC', 'Microsoft YaHei', 'Noto Sans CJK SC', sans-serif"
MONO="ui-monospace, SFMono-Regular, Menlo, Consolas, monospace"
T = {
 "en": dict(eyebrow="DESKTOP CAT PET · INPUT OVERLAY",
            l1="A tiny native black cat that types,", l2="mouses and games right along with you.",
            meta="~802 KB · no Electron · 100% local",
            desc="KuroCat: a black cat sitting at a keyboard, pressing keys K and C while its other paw rests on the mouse. Native desktop pet for macOS, Windows and Linux."),
 "zh": dict(eyebrow="桌面猫咪 · 键鼠全状态映射",
            l1="一只陪你打字、玩鼠标、", l2="打游戏的原生小黑猫。",
            meta="~802 KB · 非 Electron · 纯本地",
            desc="KuroCat：一只坐在键盘后的小黑猫，正按下 K 和 C 键，另一只爪子搭在鼠标上。支持 macOS、Windows、Linux 的原生桌面宠物。"),
 "ru": dict(eyebrow="КОТ-ПИТОМЕЦ · ОВЕРЛЕЙ КЛАВИАТУРЫ И МЫШИ",
            l1="Крошечный нативный чёрный кот:", l2="печатает, кликает и играет вместе с вами.",
            meta="~802 КБ · без Electron · всё локально",
            desc="KuroCat: чёрный кот сидит за клавиатурой и нажимает клавиши K и C, другой лапой держа мышь. Нативный питомец для рабочего стола macOS, Windows и Linux."),
}[lang]
o=[]
a=o.append
a(f'''<svg xmlns="http://www.w3.org/2000/svg" width="1200" height="420" viewBox="0 0 1200 420" role="img" aria-labelledby="title desc">
  <title id="title">KuroCat</title>
  <desc id="desc">{T["desc"]}</desc>
  <defs>
    <linearGradient id="desk" x1="0" y1="0" x2="1" y2="1">
      <stop offset="0" stop-color="#D5DAD4"/>
      <stop offset="1" stop-color="#B9C0BA"/>
    </linearGradient>
    <radialGradient id="glow">
      <stop offset="0" stop-color="{EYE}" stop-opacity="0.75"/>
      <stop offset="1" stop-color="{EYE}" stop-opacity="0"/>
    </radialGradient>
    <clipPath id="frame"><rect width="1200" height="420" rx="28"/></clipPath>
  </defs>

  <rect width="1200" height="420" rx="28" fill="url(#desk)"/>
''')
# ---------- title block
tsize = 112
a(f'''  <g id="title-block" font-family="{SANS}">
    <text x="64" y="84" font-family="{MONO}" font-size="18" font-weight="600" letter-spacing="2.4" fill="#4A504C">{T["eyebrow"]}</text>
    <text x="58" y="196" font-size="{tsize}" font-weight="800" letter-spacing="-4" fill="{INK}">KuroCat</text>
    <text x="64" y="246" font-size="29" font-weight="500" fill="#2A2E2B">{T["l1"]}</text>
    <text x="64" y="284" font-size="29" font-weight="500" fill="#2A2E2B">{T["l2"]}</text>
''')
# platform keycaps
x=64
for label,w in (("macOS",104),("Windows",124),("Linux / UOS",156)):
    a(f'''    <g transform="translate({x} 312)">
      <rect y="4" width="{w}" height="40" rx="9" fill="{INK}"/>
      <rect width="{w}" height="38" rx="9" fill="{CAP}" stroke="{INK}" stroke-width="2"/>
      <text x="{w/2}" y="26" text-anchor="middle" font-size="19" font-weight="600" fill="{INK}">{label}</text>
    </g>
''')
    x+=w+12
a(f'''    <text x="64" y="388" font-family="{MONO}" font-size="18" fill="#4A504C">{T["meta"]}</text>
  </g>
''')
# ---------- cat scene
a('  <g id="cat-scene" clip-path="url(#frame)">\n')
# tail (behind body) — curls out to the right
a(f'    <path d="M1010 300 C1060 296 1080 270 1092 246 C1100 230 1120 226 1126 240 C1130 250 1120 254 1112 258 C1100 282 1080 316 1012 322 Z" fill="{INK}"/>\n')
# body + head as one seamless shape
a(f'''    <path d="M842 140 L834 62 Q836 52 846 58 L888 98 Q920 90 952 98 L994 58 Q1004 52 1006 62 L998 140
             C1012 172 1010 200 1004 220 C1030 260 1036 300 1030 340 L812 340 C806 300 812 260 836 220 C830 200 828 172 842 140 Z" fill="{INK}"/>
''')
# eyes
for cx in (882, 958):
    a(f'''    <ellipse cx="{cx}" cy="160" rx="21" ry="23" fill="{EYE}"/>
    <ellipse cx="{cx+1}" cy="160" rx="5.5" ry="17" fill="{INK}"/>
    <circle cx="{cx+8}" cy="150" r="3.2" fill="#FFFFFF" opacity="0.9"/>
''')
# whiskers
a('    <g stroke="#C9CCC9" stroke-width="1.6" stroke-linecap="round" fill="none">\n')
for dy in (-6,0,6):
    a(f'      <path d="M852 {190+dy} Q834 {189+dy*1.4} 816 {192+dy*2}"/>\n')
    a(f'      <path d="M988 {190+dy} Q1006 {189+dy*1.4} 1024 {192+dy*2}"/>\n')
a('    </g>\n')
# chest leg lines
a('    <g stroke="#3A3B40" stroke-width="2" stroke-linecap="round" fill="none">\n      <path d="M880 230 Q884 270 890 300"/>\n      <path d="M962 230 Q958 270 954 300"/>\n    </g>\n')
# arm reaching to mouse
a(f'    <path d="M846 236 C826 264 804 296 782 326 C776 334 784 342 790 336 C814 308 842 280 862 256 Z" fill="{INK}"/>\n')
a('    <path d="M850 246 C830 272 810 300 790 322" stroke="#3A3B40" stroke-width="2" fill="none" stroke-linecap="round"/>\n')
# mouse (drawn before paw tip? draw mouse then paw on top)
a(f'''    <g id="mouse">
      <ellipse cx="770" cy="362" rx="22" ry="28" fill="{BEZ}"/>
      <ellipse cx="770" cy="358" rx="21" ry="27" fill="#FBFAF6" stroke="{INK}" stroke-width="2"/>
      <path d="M770 344 L770 360" stroke="{ORG}" stroke-width="3" stroke-linecap="round"/>
    </g>
    <ellipse cx="778" cy="340" rx="11" ry="9" fill="{INK}"/>
''')
# keyboard
kx, ky, kw, kh = 790, 300, 370, 104
a(f'    <g id="keyboard" transform="rotate(4 {kx+kw/2} {ky+kh/2})">\n')
a(f'      <rect x="{kx+3}" y="{ky+8}" width="{kw}" height="{kh}" rx="12" fill="#000" opacity="0.18"/>\n')
a(f'      <rect x="{kx}" y="{ky}" width="{kw}" height="{kh}" rx="12" fill="{BEZ}"/>\n')
cols, rows = 14, 5
pad, gap = 12, 4
uw = (kw-2*pad-(cols-1)*gap)/cols
uh = (kh-2*pad-(rows-1)*gap)/rows
pressed = {(1,3),(1,10)}
for r in range(rows):
    if r==4:
        layout=[1.5,1,1,6.5,1,1,1,1]  # space row
    elif r==2:
        layout=[1.8]+[1]*11+[1.2+ (cols-13-1.8-1.2+1)]
    else:
        layout=[1]*cols
    # normalise to cols
    s=sum(layout); layout=[v*cols/s for v in layout]
    x=kx+pad
    for i,u in enumerate(layout):
        w=u*uw+(u-1)*gap
        y=ky+pad+r*(uh+gap)
        fill=CAP
        if (r==2 and i==0) or (r==4 and i==len(layout)-1): fill=ORG
        a(f'      <rect x="{x:.1f}" y="{y:.1f}" width="{w:.1f}" height="{uh:.1f}" rx="2.6" fill="{fill}"/>\n')
        if (r,i) in pressed:
            a(f'      <ellipse cx="{x+w/2:.1f}" cy="{y+uh/2:.1f}" rx="34" ry="20" fill="url(#glow)"/>\n')
        x+=w+gap
a('    </g>\n')
# paws pressing keys
for px in (880, 966):
    a(f'    <ellipse cx="{px}" cy="318" rx="15" ry="12" fill="{INK}"/>\n')
    a(f'    <rect x="{px-15}" y="290" width="30" height="28" fill="{INK}"/>\n')
# keycap popups
for px,ch in ((872,"K"),(978,"C")):
    a(f'''    <g transform="translate({px-24} 236)" font-family="{SANS}">
      <rect y="3" width="48" height="46" rx="10" fill="{INK}"/>
      <rect width="48" height="44" rx="10" fill="#FFFFFF" stroke="{INK}" stroke-width="2.4"/>
      <text x="24" y="31" text-anchor="middle" font-size="24" font-weight="700" fill="{INK}">{ch}</text>
    </g>
''')
a('  </g>\n</svg>\n')
open(out,"w").write("".join(o))
