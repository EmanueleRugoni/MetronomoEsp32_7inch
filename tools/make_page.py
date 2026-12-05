# Rigenera src/web_page.h da web/index.html (esegui dopo aver modificato la pagina)
import pathlib
root = pathlib.Path(__file__).resolve().parent.parent
html = (root / "web" / "index.html").read_text(encoding="utf-8")
assert ')rawliteral"' not in html
(root / "src" / "web_page.h").write_text(
    "#pragma once\n// Generato da web/index.html con tools/make_page.py - non modificare a mano\n"
    "const char INDEX_HTML[] PROGMEM = R\"rawliteral(" + html + ")rawliteral\";\n", encoding="utf-8")
print("ok", len(html), "byte")
