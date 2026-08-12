# level01

Flag: `kooda7puivaav1idi4f57q8iq0`

**Step 1.** The home directory is empty. Look at running processes for
anything owned by `flag01`:

```bash
ps -ef | grep -v '\[.*\]'
```

**What we find.** A long lived process where `flag01` runs `gargoyle` and
passes the token straight on the command line:

```
flag01  681  1  0 ... /opt/snowcrash/level01/gargoyle kooda7puivaav1idi4f57q8iq0
```

**Step 2.** Filter directly:

```bash
ps -ef | grep -E 'flag01|gargoyle' | grep -v grep
```

The last argv token is the flag and the password for level02.
