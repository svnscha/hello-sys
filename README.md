# hello-sys

Windows kernel debugging in VS Code - a working demo.

A minimal kernel driver (`hello.sys`) you can build with CMake - no classic WDK
install, the WDK comes as NuGet packages - load on a KD-enabled VM, and debug
from VS Code with the
[dap-dbgeng](https://marketplace.visualstudio.com/items?itemName=svnscha.vscode-dap-dbgeng)
debug adapter: break-in, breakpoints on `DriverEntry` / `HelloUnload`,
`DbgPrint` output.

The driver ([`src/hello.c`](src/hello.c)) is the smallest real legacy software
driver (no PnP, no INF): `DriverEntry` logs a hello line, `HelloUnload` logs
goodbye - just enough to watch load and unload under the debugger.

## Prerequisites

- Visual Studio 2022 with the **Desktop development with C++** workload
  (provides `cl.exe` and CMake).
- The WDK + SDK NuGet packages ([`packages.config`](packages.config)):

  ```powershell
  ./Restore-Wdk.ps1
  ```

  [`cmake/FindWDKNuGet.cmake`](cmake/FindWDKNuGet.cmake) finds them in the
  per-user global cache (`%USERPROFILE%\.nuget\packages`) or the local
  `.\packages` dir. Pin a version with `-DWDK_SDK_VERSION=10.0.26100.0`;
  otherwise the highest available is used.

- VS Code with the extensions recommended by this workspace
  (`svnscha.vscode-dap-dbgeng`, `ms-vscode.cpptools`).

## Build

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Debug
# -> build/Debug/hello.sys  (subsystem: Native, entry: GsDriverEntry)
```

## One-time target VM setup

Use a **throwaway VM** with SSH access (key auth, admin user). On the VM
(elevated), enable test signing and kernel debugging over KDNET, then reboot
(disable Secure Boot in the VM firmware first if it's on):

```cmd
bcdedit /set testsigning on
bcdedit /debug on
bcdedit /dbgsettings net hostip:<HOST-IP> port:50005 key:1.2.3.4
shutdown /r /t 0
```

If Memory Integrity / HVCI is enabled, disable it - a test-signed driver still
won't load with it on.

The debug extension reaches the VM over ssh (key auth, no password prompts) and
the ssh user must be an administrator on it.

Register the kernel service once, over ssh. The path does not have to exist
yet - the first F5 puts the driver there:

```cmd
sc.exe create hello type= kernel binPath= C:\hello.sys
```

## Debug it

1. Set a breakpoint on `DriverEntry` in `src/hello.c`.
2. Hit **F5** (*Debug (Kernel Attach)*). It hits.

That is the whole loop. [`.vscode/launch.json`](.vscode/launch.json) drives it
with the debug extension's `target` hooks, each one a plain PowerShell command
line you can read and change:

| Hook | What runs |
| --- | --- |
| `beforeSession` | Test-sign `hello.sys`, then deploy it over the registered service's binary on the target. |
| `afterConfigurationDone` | `sc.exe start hello` - once breakpoints are armed, so `DriverEntry` hits. |
| `afterSessionEnd` | `sc.exe stop hello`, so the next round starts clean. |

The commands call scripts that ship with the extension (`${dbgengScripts}`);
swap in your own if your driver needs different steps. The `connectionString`
must match the target's `bcdedit /dbgsettings`, and `host` is the ssh
destination.

`HelloUnload` takes a breakpoint too - it is hit by the stop hook when the
session ends, or by `sc.exe stop hello` by hand. `sc.exe delete hello` removes
the service.

Driver output lands in the debugger: both lines log at `DPFLTR_ERROR_LEVEL` so
they show without touching the `DbgPrint` filter mask.

## License

[MIT](LICENSE)
