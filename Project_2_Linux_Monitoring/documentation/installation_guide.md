# Installation and execution guide

## Supported environment

The application targets a Linux shell using Bash and standard utilities. Ubuntu 22.04/24.04 and Ubuntu on WSL 2 are suitable. Windows PowerShell can launch it through the repository's `tools/windows/Run-Assessment.ps1` helper, but the application itself still executes inside Ubuntu.

## Ubuntu installation

```bash
sudo apt update
sudo apt install -y bash coreutils procps util-linux
```

The core commands include `hostname`, `uname`, `uptime`, `awk`, `date`, `free`, `df`, `ps`, `tail`, `journalctl` (where available), and `kill`.

## Run tests

From the repository root:

```bash
bash Project_2_Linux_Monitoring/tests/run_tests.sh
```

## Run the application

```bash
bash Project_2_Linux_Monitoring/scripts/system_monitor.sh
```

Alternatively:

```bash
cd Project_2_Linux_Monitoring
chmod +x scripts/system_monitor.sh
./scripts/system_monitor.sh
```

Run as your regular user. The process termination option deliberately refuses to operate when the monitor is elevated as root.

## Optional local configuration

```bash
cp config/monitor.conf.example config/monitor.conf
```

Edit the thresholds in `config/monitor.conf`. This is executable shell syntax and should only contain settings written by the owner of the computer.

## Windows Surface + WSL

Open PowerShell in the repository root:

```powershell
Set-ExecutionPolicy -Scope Process Bypass
.\tools\windows\Run-Assessment.ps1 -Project project2
```

The script discovers an installed Ubuntu distribution, maps the Windows repository path into WSL and invokes the Bash entry point.
