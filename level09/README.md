# level09

Flag: `s19q3m3u4toaequegh8ahpicel`

**Step 1.** Look at the SUID binary and its strings:

```bash
ls -la /opt/snowcrash/level09/da5id
strings /opt/snowcrash/level09/da5id | grep -Ei 'token|iheart|pwn'
```

**What we find.** A leftover literal: `Iheartpwnage`. The binary compares
its argv byte by byte against that constant and prints the flag on
success.

**Step 2.** Run it with the token:

```bash
/opt/snowcrash/level09/da5id Iheartpwnage
# TOKEN ACCEPTED.
# Flag: s19q3m3u4toaequegh8ahpicel
```
