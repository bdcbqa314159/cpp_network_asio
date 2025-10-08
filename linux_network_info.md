# Linux Network Information Cheat Sheet

This guide covers the essential commands to view network configuration and status on Linux, similar to `ipconfig /all` on Windows.

## Show All Network Interfaces

```bash
ifconfig -a
```

- Shows all network interfaces and their details (IP, MAC, status).
- May not be installed by default; use `ip` command as modern alternative.

## Modern Alternative: ip

```bash
ip addr show
```

- Displays all IP addresses and interface details.

## Show Routing Table

```bash
ip route show
```

- Shows current routing table.

## Show DNS Information

```bash
cat /etc/resolv.conf
```

- Lists DNS servers used by the system.

## Show Network Manager Details (if available)

```bash
nmcli device show
```

- Shows detailed info for all network devices (requires NetworkManager).

## Show All Connections (TCP/UDP)

```bash
netstat -tulpn
```

- Lists all listening ports and connections.

## Show Interface Statistics

```bash
ip -s link
```

- Displays statistics for each network interface.

---

These commands will help you inspect and troubleshoot network configuration on any Linux system. For more details, check the man pages:

```bash
man ifconfig
man ip
man netstat
man nmcli
```
