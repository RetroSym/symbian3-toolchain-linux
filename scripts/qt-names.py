"""Adds the usual names (QtCore/, QString) next to the SDK's lower-case Qt headers, as symlinks."""
import os, re, sys
mw = sys.argv[1]
MODULES = "Qt3Support QtCore QtDBus QtDeclarative QtDesigner QtGui QtHelp QtMultimedia QtNetwork QtOpenGL " \
          "QtOpenVG QtScript QtScriptTools QtSql QtSvg QtTest QtUiTools QtWebKit QtXml QtXmlPatterns".split()
def link(target, path):
    if not os.path.lexists(path):
        os.symlink(target, path)
        return 1
    return 0
n = 0
for m in MODULES:
    d = os.path.join(mw, m.lower())
    if not os.path.isdir(d):
        continue
    n += link(m.lower(), os.path.join(mw, m))
    files = os.listdir(d)
    words = {}
    for f in files:
        if f.endswith(".h"):
            for w in re.findall(r"\bQ[A-Za-z0-9]+\b", open(os.path.join(d, f), errors="replace").read()):
                if not w.isupper():
                    words.setdefault(w.lower(), w)
    words[m.lower()] = m
    for f in files:
        if "." not in f and f in words:
            n += link(f, os.path.join(d, words[f]))
print("Qt names added:", n)
