# Dev review pack (internal)

`make_devpack.py` drives the PC harness through every screen of the game, takes screenshots,
numbers the things on them, and writes:

- `docs/dev/maps/*.png`     each whole map with numbered footnotes
- `docs/dev/screens/*.png`  every screen (day and night) with numbered footnotes
- `docs/dev/Wizards_Keep_Dev_Review.pdf`  all of the above plus the expected-behaviour write-up

```
tools/host/build.sh
python3 tools/devpack/make_devpack.py
```

Not user-facing. Needs Pillow and reportlab.
