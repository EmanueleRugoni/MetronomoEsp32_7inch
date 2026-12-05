# Rigenera src/web_page.h, docs/index.html e index.html da web/index.html (esegui dopo aver modificato la pagina)
import pathlib
root = pathlib.Path(__file__).resolve().parent.parent
html = (root / "web" / "index.html").read_text(encoding="utf-8")
assert ')rawliteral"' not in html
(root / "src" / "web_page.h").write_text(
    "#pragma once\n// Generato da web/index.html con tools/make_page.py - non modificare a mano\n"
    "const char INDEX_HTML[] PROGMEM = R\"rawliteral(" + html + ")rawliteral\";\n", encoding="utf-8")
# stessa pagina per GitHub Pages (funziona sia con la cartella principale sia con /docs)
for dest in (root / "docs" / "index.html", root / "index.html"):
    dest.write_text(html, encoding="utf-8")
print("ok", len(html), "byte")
