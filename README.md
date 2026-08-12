# SnowCrash

A wargame on a single deliberately vulnerable Ubuntu VM. Each level runs as
a distinct user and hides a file whose content is the SSH password for the
next level. The mandatory path goes from level00 to level10. Beyond that,
five independent bonus challenges live under separate `bonusNN` accounts.

Access is over SSH on port 4242. The starting account is `level00` with the
same password. The bonus track starts at `bonus01` with the same password.

## Layout

```
level00 ... level10     mandatory levels, one folder each
bonus01 ... bonus05     bonus levels, one folder each
```

Each folder contains:

* `flag` the recovered token
* `README.md` a short step by step writeup in the same format everywhere
* `resources/` any scripts or auxiliary files used, source only

## Rules

The subject forbids brute forcing the SSH service and requires the
repository to contain no binaries. Both are respected here. Offline
cracking of captured material is used only where it is the intended
technique, for example recovering the passphrase of an encrypted SSH key.
Files pulled from the VM during evaluation stay out of the repository.
