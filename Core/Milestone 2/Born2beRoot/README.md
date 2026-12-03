*This project has been created as part of the 42 curriculum by zheng.*

# Born2BeRoot

## Description

Born2BeRoot is a 42 system-administration project. Its goal is to create and secure a Linux server inside a virtual machine, then demonstrate an understanding of Linux users, storage, networking, services, and system monitoring.

This project uses Debian in VirtualBox. The configured machine provides SSH access on port `4242`, uses UFW as its firewall, and runs a monitoring script from cron.

## Instructions

1. Install VirtualBox and create or open the Debian VM configured for this project.
2. Start the VM and log in with the `zheng` account.
3. To connect from the host
   ```sh
   ssh -p 4242 zheng@<VM-IP>
   ```

## Project description

### Debian vs Rocky Linux

Both are stable Linux distributions suitable for a server, but they serve different ecosystems. Debian uses APT and `.deb` packages, has extensive community documentation, and is a common choice for learning and general-purpose servers. Rocky Linux tracks compatibility with Red Hat Enterprise Linux, using DNF and RPM; it is a better fit when practicing RHEL-style enterprise administration.

Debian's broad learning resources and APT workflow make it approachable for this project, though its stable release can have older package versions and it does not mirror RHEL conventions. Rocky provides RHEL compatibility and an enterprise-oriented default stack, but its package-management conventions differ from Debian-focused materials. Debian was selected here because it fits the project instructions and available Born2BeRoot references.

### AppArmor vs SELinux

Both are mandatory access control (MAC) systems: they restrict what processes can do beyond ordinary user and file permissions. AppArmor policies primarily identify files by path and are generally simpler to read and adjust. SELinux uses labels and policy rules to provide fine-grained controls, but understanding and troubleshooting those policies can take more effort.

Neither replaces a network firewall. Debian commonly uses AppArmor, while SELinux is closely associated with Rocky/RHEL systems. This project uses Debian; its explicitly configured network control is UFW.

### UFW vs firewalld

Both tools manage Linux firewall rules. UFW offers a concise interface for straightforward rules, making it easy to allow a specific service such as SSH on port `4242`. firewalld organizes rules around network zones and supports runtime changes separately from permanent configuration, which is useful when a server moves between network roles.

UFW is a good fit for this project's small, fixed firewall configuration and is the firewall configured here. firewalld is more suited to zone-based policies and is commonly used in Rocky/RHEL environments.

### VirtualBox vs UTM

Both run virtual machines, but their host-platform strengths differ. VirtualBox supports Windows, Linux, and macOS hosts. UTM is designed for Apple platforms and integrates with Apple's virtualization framework, especially on Apple Silicon Macs; it is less suitable when the host is Windows or Linux.

VirtualBox was selected for its cross-platform availability and compatibility with the project's learning resources. On supported Mac hardware, UTM can integrate more naturally with macOS; performance in either product depends on whether the guest can use hardware virtualization or must be emulated.

## Resources

- [42 Born2BeRoot evaluation preparation](https://noreply.gitbook.io/born2beroot/correction-preparation/evaluation-answer.md) — concepts and evaluation questions.
- [Debian installation guide](https://www.debian.org/releases/stable/installmanual) — installing and configuring Debian.
- [Debian AppArmor wiki](https://wiki.debian.org/AppArmor) — AppArmor on Debian.
- [UFW manual](https://manpages.debian.org/bookworm/ufw/ufw.8.en.html) — UFW commands and behavior.
- [Rocky Linux documentation](https://docs.rockylinux.org/) — Rocky Linux administration.
- [Rocky Linux SELinux guide](https://docs.rockylinux.org/guides/security/selinux/) — SELinux concepts and configuration.
- [firewalld documentation](https://firewalld.org/documentation/) — zones and firewall configuration.
- [VirtualBox User Manual](https://www.virtualbox.org/manual/) — VM creation, networking, and storage.
- [UTM documentation](https://docs.getutm.app/) — virtualization and emulation on Apple platforms.

### Use of AI

AI assistance was used to explain the operating-system, MAC, firewall, and virtualization comparisons, and present the VM usage instructions.