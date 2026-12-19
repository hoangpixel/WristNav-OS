"""Lightweight checks for the Markdown conventions used in this repo."""
from pathlib import Path
import re
import subprocess
import sys
from urllib.parse import unquote, urlsplit


def scan(path, errors):
    anchors = set()
    links = []
    fence = None
    columns = None
    for number, line in enumerate(path.read_text(encoding="utf-8-sig").splitlines(), 1):
        where = f"{path}:{number}"
        if fence:
            if re.fullmatch(r" {0,3}" + fence[0] + "{" + str(len(fence)) + r",}\s*", line):
                fence = None
            continue
        marker = re.match(r" {0,3}(`{3,}|~{3,})", line)
        if marker:
            fence = marker[1]
            columns = None
            continue
        if re.match(r"^(<<<<<<< |=======|>>>>>>> )", line):
            errors.append(f"{where}: merge marker")
        # Named anchors keep links from the original Vietnamese reports working.
        named = re.fullmatch(r'<a name="([\w-]+)"></a>', line)
        if named:
            anchors.add(named[1])
        heading = re.match(r"^#{1,6}\s+(.+)", line)
        if heading:
            slug = re.sub(r"[^\w -]", "", heading[1].strip().lower()).replace(" ", "-")
            anchor = slug
            i = 0
            while anchor in anchors:
                i += 1
                anchor = f"{slug}-{i}"
            anchors.add(anchor)
        line = re.sub(r"`[^`]*`", "code", line)
        if line.startswith("|"):
            width = line.replace(r"\|", "").count("|")
            if columns is not None and width != columns:
                errors.append(f"{where}: inconsistent table")
            columns = width
        else:
            columns = None
        for match in re.finditer(r"\]\(([^)\s]*)\)", line):
            link = match[1]
            url = urlsplit(link)
            if not (url.scheme or url.netloc):
                links.append((where, link, url))
    if fence or not anchors:
        errors.append(f"{path}: unclosed code block or missing heading")
    return anchors, links


def main():
    names = subprocess.check_output(["git", "ls-files", "-z"]).decode().split("\0")
    tracked = set(filter(None, names))
    errors = []
    docs = {name: scan(Path(name), errors) for name in tracked if name.lower().endswith(".md")}
    if not docs:
        raise SystemExit("No Markdown files found")
    count = 0
    for name, (_, links) in docs.items():
        for where, link, url in links:
            count += 1
            dest = unquote(url.path)
            path = Path(name).parent / dest if dest else Path(name)
            if dest.startswith("/"):
                path = Path(dest.lstrip("/"))
            try:
                key = path.resolve().relative_to(Path.cwd()).as_posix()
            except ValueError:
                errors.append(f"{where}: outside repository {link}")
                continue
            if not link or (key not in tracked and not any(n.startswith(key + "/") for n in tracked)):
                errors.append(f"{where}: missing target {link}")
            elif url.fragment and key in docs and unquote(url.fragment) not in docs[key][0]:
                errors.append(f"{where}: missing heading {link}")
    if errors:
        sys.exit("\n".join(sorted(errors)))
    print(f"PASS {len(docs)} Markdown files, {count} local links")


if __name__ == "__main__":
    main()
