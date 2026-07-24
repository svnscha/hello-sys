// hello.c - the smallest real kernel driver: load, say hello, unload.
//
// Loaded as a legacy software driver (no PnP, no INF needed):
//   sc create hello type= kernel binPath= C:\path\to\hello.sys
//   sc start  hello        // -> DriverEntry
//   sc stop   hello        // -> HelloUnload
//   sc delete hello
//
// Both routines log at ERROR level so the lines show in the kernel debugger /
// DebugView without touching the DbgPrint filter mask. Put breakpoints on
// DriverEntry and HelloUnload to watch load and unload under the debugger.

#include <ntddk.h>

DRIVER_INITIALIZE DriverEntry;
DRIVER_UNLOAD HelloUnload;

_Use_decl_annotations_ VOID HelloUnload(PDRIVER_OBJECT DriverObject)
{
    UNREFERENCED_PARAMETER(DriverObject);

    DbgPrintEx(DPFLTR_IHVDRIVER_ID, DPFLTR_ERROR_LEVEL, "[hello] unloaded\n");
}

_Use_decl_annotations_ NTSTATUS DriverEntry(PDRIVER_OBJECT DriverObject, PUNICODE_STRING RegistryPath)
{
    UNREFERENCED_PARAMETER(RegistryPath);

    DriverObject->DriverUnload = HelloUnload;

    DbgPrintEx(DPFLTR_IHVDRIVER_ID, DPFLTR_ERROR_LEVEL, "[hello] loaded 123\n");

    return STATUS_SUCCESS;
}
