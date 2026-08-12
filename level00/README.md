# level00

Flag: `f2av5il02puano7naaf6adaf3a`

**Step 1.** Look around the home directory:

```bash
ls -la ~
cat ~/README
find / -user flag00 2>/dev/null
```

**What we find.** Only a README with a quote, and the single binary
`/opt/snowcrash/level00/hiro`, SUID `flag00`.

**Step 2.** Run it briefly and dump its strings:

```bash
strings /opt/snowcrash/level00/hiro | grep -aE '^[A-Za-z0-9]{15,}$'
```

**What we find.** A long alphanumeric token stands out:

```
f2av5il02puano7naaf6adaf3a
```

That string is the SSH password for level01.
