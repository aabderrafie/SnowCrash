# bonus02

Flag: `cfiioecfib9aobid1abfa0ci8`

**Step 1.** Look at the binary and run it with no args:

```bash
ls -la /opt/snowcrash/bonus02/mafia
# -rwxr-x--- flagbonus02:bonus02_grp
/opt/snowcrash/bonus02/mafia
# usage: /opt/snowcrash/bonus02/mafia <document-path>
```

**Step 2.** Confirm the effective identity:

```bash
echo hello > /tmp/doc.txt
/opt/snowcrash/bonus02/mafia /tmp/doc.txt
# hello
```

**What we find.** `mafia` runs with the effective uid of `flagbonus02`
and simply prints the contents of the file passed as its argument. No
path restriction.

**Step 3.** Point it at the flag:

```bash
/opt/snowcrash/bonus02/mafia /home/flagbonus02/.flag
# cfiioecfib9aobid1abfa0ci8
```
