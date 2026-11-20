---
type: topic
status: current
description: Check scripts for the repo, what they check and how to run them.
decisions: [E137, E188]
---
# Check scripts

Scripts that check the repo and belong neither to the device nor to the platform (E137). They need only Python 3 and run from the root of the repository.

| Script | Checks | Typical finding |
|---|---|---|
| [`check_links.py`](check_links.py) | Every relative link in all Markdown files outside `archive/` (`--archive` includes it), with anchors by GitHub's rules, and the `docs` paths in `layout.json` | `anchor missing: ../software_design/firmware/control.md#…` |

```
python3 .github/tools/check_links.py
```

Exit code 0 means no findings, 1 a dead link. Run it before every PR that adds, moves or renames files or headings. The check scripts for the translation in part C are deleted with its end, they are in the git history (E188). `build.py --check` belongs to the [assembly plan](../../hardware_design/assembly_plan/README.md).
