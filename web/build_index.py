from pathlib import Path
import json
root = Path(__file__).resolve().parent.parent
files = []
for p in sorted(root.rglob("*")):
    rel = p.relative_to(root)
    if len(rel.parts) < 2 or rel.parts[0] == "web" or any(x.startswith(".") for x in rel.parts):
        continue
    if p.is_file() and p.suffix.lower() in {".md", ".txt", ".cpp"}:
        files.append({"path": rel.as_posix(), "text": p.read_text(encoding="utf-8", errors="replace")})
(root / "web" / "search-index.json").write_text(json.dumps(files, ensure_ascii=False), encoding="utf-8")
print(f"Indexed {len(files)} files")
