from pathlib import Path
import json
from markdown_it import MarkdownIt

root = Path(__file__).resolve().parent.parent
md = MarkdownIt("commonmark", {"html": False, "breaks": True}).enable(["table", "strikethrough"])
files = []
for p in sorted(root.rglob("*")):
    rel = p.relative_to(root)
    if len(rel.parts) < 2 or rel.parts[0] == "web" or any(x.startswith(".") for x in rel.parts):
        continue
    if p.is_file() and p.suffix.lower() in {".md", ".txt", ".cpp"}:
        source = p.read_text(encoding="utf-8", errors="replace")
        entry = {"path": rel.as_posix(), "text": source}
        if p.suffix.lower() == ".md":
            entry["html"] = md.render(source)
        files.append(entry)
# Regression checks for headings, tables, code blocks and preservation of newlines.
sample = md.render("# Heading\n\n**bold**\nnext\n\n| A | B |\n|---|---|\n| 1 | 2 |\n\n```cpp\nint main() {\n    return 0;\n}\n```\n")
assert "<h1>Heading</h1>" in sample and "<strong>bold</strong>" in sample
assert "<table>" in sample and "<br" in sample
assert "int main() {\n    return 0;\n}" in sample
assert "<script>" not in md.render("<script>alert(1)</script>")
assert any(f["path"].endswith("/review.md") and "<h" in f["html"] for f in files)
(root / "web" / "search-index.json").write_text(json.dumps(files, ensure_ascii=False), encoding="utf-8")
print(f"Indexed {len(files)} files; Markdown regression checks passed")
