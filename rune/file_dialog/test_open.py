"""Run the native FileChooser against a private bus with no service activation."""
from contextlib import contextmanager
from pathlib import Path
from tempfile import TemporaryDirectory
import os
import subprocess
import sys

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
SAVE = [
    (0, ["file:///home/a/My%20Export%20%E5%BD%95.csv"], "/home/a/My Export 录.csv".encode()),
    (0, ["file://localhost/tmp/a%2fb", "file:///tmp/second"], b"/tmp/a/b"),
    (0, ["file://LOCALHOST/tmp/a"], b"/tmp/a"),
    (0, [], b""),
    (0, ["file:///tmp/100%"], b"/tmp/100%"),
    (0, ["file:///tmp/1%2"], b"/tmp/1%2"),
    (0, ["file:///tmp/%zz"], b"/tmp/%zz"),
    (0, ["file:///tmp/%FF"], bytes.fromhex("2f746d702fff")),
    (0, ["file://server/share/a"], None),
    (0, ["https://example.com/a"], None),
    (1, ["file:///tmp/a"], b""),
    (2, [], b""),
    (3, [], None),
    (0, ["file:///tmp/ok", "https://example.com/bad"], b"/tmp/ok"),
    (0, ["https://example.com/bad", "file:///tmp/ok"], None),
    (0, ["file:///tmp/bad%00name"], None),
    (0, ["file:///tmp/%23%3F?query#fragment"], b"/tmp/#?"),
]

PORTAL = "org.freedesktop.portal.Desktop"
DESKTOP = "/org/freedesktop/portal/desktop"
CONFIG = """<busconfig>
  <type>session</type>
  <listen>unix:path={path}</listen>
  <auth>EXTERNAL</auth>
  <policy context="default">
    <allow user="*"/><allow own="*"/><allow send_destination="*"/>
    <allow receive_sender="*"/>
  </policy>
</busconfig>
"""


# Rune file_dialog/portal_format.rs, all seven assertions of one pinned test.
OUTCOME_MANY = {
    "ordered": (0, ["file:///home/a/My%20Export%20%E5%BD%95.csv",
                    "file://localhost/tmp/a%2fb"], "/home/a/My Export 录.csv\0/tmp/a/b".encode()),
    "empty": (0, [], b""),
    "mixed": (0, ["file:///tmp/ok", "https://example.com/bad"], None),
    "remote": (0, ["file://server/share/a"], None),
    "cancelled": (1, ["file:///tmp/a"], b""),
    "ended": (2, [], b""),
    "error": (3, [], None),
}


def serve(address, scenario):
    import dbus
    import dbus.service
    from dbus.mainloop.glib import DBusGMainLoop
    from gi.repository import GLib
    DBusGMainLoop(set_as_default=True)
    bus = dbus.bus.BusConnection(address)
    name = dbus.service.BusName(PORTAL, bus=bus, do_not_queue=True)
    loop = GLib.MainLoop()

    def emit(path, code, uris):
        signal = dbus.lowlevel.SignalMessage(path, "org.freedesktop.portal.Request", "Response")
        options = {
            "choices": dbus.Array([("enc", "utf8")], signature="(ss)"),
            "current_filter": dbus.Struct(("Files", dbus.Array([(0, "*")], signature="(us)"))),
            "uris": dbus.Array(uris, signature="s"),
            "writable": dbus.Boolean(False),
        }
        if scenario == "map_list":
            options = {"uris": dbus.Array(["file:///tmp/a%20b", "file:///tmp/c"], signature="s")}
        elif scenario == "map_absent":
            options = {}
        elif scenario == "map_wrong_type":
            options = {"uris": dbus.UInt32(7)}
        signal.append(code, options, signature="ua{sv}")
        bus.send_message(signal)
        bus.flush()
        return False

    class Portal(dbus.service.Object):
        @dbus.service.method("org.freedesktop.portal.FileChooser", in_signature="ssa{sv}",
                             out_signature="o", sender_keyword="sender")
        def OpenFile(self, parent, title, options, sender=None):
            assert parent == "" and options["modal"] and not scenario.startswith("save_")
            if scenario.startswith("single_"):
                assert title == "" and set(options) == {"modal", "handle_token"}
            elif scenario.startswith("folder_"):
                assert title == "" and set(options) == {"modal", "handle_token", "directory"}
                assert options["directory"]
            else:
                assert title == "Attach files" and options["multiple"]
                assert set(options) == {"modal", "handle_token", "multiple"}
            return self.respond(options, sender)

        @dbus.service.method("org.freedesktop.portal.FileChooser", in_signature="ssa{sv}",
                             out_signature="o", sender_keyword="sender")
        def SaveFile(self, parent, title, options, sender=None):
            assert scenario.startswith("save_") and parent == "" and title == "Save a copy"
            assert set(options) == {"modal", "handle_token"} and options["modal"]
            return self.respond(options, sender)

        def respond(self, options, sender):
            token = options["handle_token"]
            path = DESKTOP + "/request/" + sender[1:].replace(".", "_") + "/" + token
            emit(path + "_wrong", 0, ["file:///unexpected"])
            if scenario == "other":
                path += "_returned"
            if scenario == "bye":
                GLib.timeout_add(20, loop.quit)
                return path
            code = {"cancel": 1, "ended": 2, "error": 3}.get(scenario, 0)
            uris = {
                "many": ["file:///home/a/My%20Export%20%E5%BD%95.csv", "file://LOCALHOST/tmp/a%2fb",
                         "file:///tmp/%FF%0A%3F%23?query", "file:///tmp/100%#tag", "file:///tmp/%zz"],
                "mixed": ["file:///ok", "https://example.com/bad"],
                "nul": ["file:///ok", "file:///tmp/a%00b"],
                "large": ["file:///tmp/" + "x"*3000]*100,
                "oversize": ["file:///tmp/" + "x"*3000]*350,
            }.get(scenario, ["file:///tmp/ok"])
            if scenario.startswith(("save_", "folder_", "single_")):
                case = scenario.split("_", 1)[1]
                if case == "cancel":
                    code, uris = 1, []
                elif case.startswith("list="):
                    uris = Path(case[5:]).read_text().splitlines()
                else:
                    code, uris, _ = SAVE[int(case)]
            if scenario.startswith("pinned_"):
                code, uris, _ = OUTCOME_MANY[scenario.removeprefix("pinned_")]
            if scenario.startswith("list="):
                uris = Path(scenario[5:]).read_text().splitlines()
            if scenario == "early":
                emit(path, code, uris)
            else:
                GLib.timeout_add(5, emit, path, code, uris)
            return path

    portal = Portal(name, DESKTOP)
    print("ready", flush=True)
    loop.run()


@contextmanager
def private_bus():
    with TemporaryDirectory() as directory:
        base = Path(directory)
        config = base / "private.conf"
        config.write_text(CONFIG.format(path=base / "bus"))
        with subprocess.Popen(["dbus-daemon", "--nofork", "--config-file=" + str(config),
                               "--print-address=1"], stdout=subprocess.PIPE, text=True) as daemon:
            try:
                address = daemon.stdout.readline().strip()
                assert address.startswith("unix:path=")
                yield base, address
            finally:
                daemon.terminate()


@contextmanager
def portal_service(address, scenario):
    with subprocess.Popen([sys.executable, __file__, address, scenario],
                          stdout=subprocess.PIPE, text=True) as service:
        try:
            assert service.stdout.readline().strip() == "ready"
            yield {"DBUS_SESSION_BUS_ADDRESS": address}
        finally:
            service.terminate()


@contextmanager
def mock_portal(paths, *, save=False, single=False, folder=False):
    """Yield a child environment overlay. None cancels, a sequence selects files."""
    with private_bus() as (base, address):
        scenario = "cancel"
        if paths is not None:
            choices = base / "choices"
            choices.write_text("".join(Path(os.fsdecode(p)).as_uri() + "\n" for p in paths))
            scenario = "list=" + str(choices)
        modes = [name for name, on in (("save", save), ("single", single), ("folder", folder)) if on]
        if len(modes) > 1:
            raise ValueError("Choose only one file dialog mode")
        if modes:
            scenario = modes[0] + "_" + scenario
        with portal_service(address, scenario) as env:
            yield env


def run_case(command, address, scenario, expected):
    env = {"DBUS_SESSION_BUS_ADDRESS": address}
    if scenario == "runtime":
        env = {"XDG_RUNTIME_DIR": str(Path(address.split("=", 1)[1].split(",")[0]).parent)}
    with portal_service(address, scenario):
        result = subprocess.run(command, env=env, capture_output=True, timeout=5)
        assert result.returncode == (7 if expected is None else 0), (
            scenario, result.returncode, result.stdout[:100], result.stderr)
        assert result.stdout == (expected or b""), (scenario, result.stdout[:100])


def outcome_many_decodes_all_uris_and_rejects_non_local_ones(command, address):
    for name, (_, _, expected) in OUTCOME_MANY.items():
        run_case(command, address, "pinned_" + name, expected)
    print(command[-1].name, "outcome_many_decodes_all_uris_and_rejects_non_local_ones",
          len(OUTCOME_MANY), "passed")


def reply_uris_are_read_from_the_results_map_multiple_only(command, address):
    # Only the multi-selection cases. The pinned test also checks filters and saving.
    run_case(command, address, "map_list", b"/tmp/a b\0/tmp/c")
    run_case(command, address, "map_absent", b"")
    run_case(command, address, "map_wrong_type", b"")
    print(command[-1].name, "reply_uris_are_read_from_the_results_map (multiple only) 3 passed")


def main():
    cases = {"many": b"/home/a/My Export \xe5\xbd\x95.csv\0/tmp/a/b\0/tmp/\xff\n?#\0/tmp/100%\0/tmp/%zz",
             "cancel": b"", "ended": b"", "early": b"/tmp/ok",
             "runtime": b"/tmp/ok", "other": b"/tmp/ok", "mixed": None,
             "nul": None, "error": None, "bye": None,
             "large": b"\0".join([b"/tmp/" + b"x"*3000]*100), "oversize": None}
    with private_bus() as (base, address):
        for arch, runner in (("x86_64", []), ("aarch64", ["qemu-aarch64-static"])):
            binary = base / arch
            subprocess.run([ROOT / "kern-cross", "build", "rune/file_dialog/open.kn",
                            "--target", arch, "--io", "--spawn", "-o", binary],
                           cwd=ROOT, check=True)
            for bus_address, status in ((address, 7), ("tcp:host=invalid", 1),
                                        ("unix:path=/tmp/%00", 1)):
                result = subprocess.run(runner + [binary], timeout=5, capture_output=True,
                                        env={"DBUS_SESSION_BUS_ADDRESS": bus_address})
                assert result.returncode == status and not result.stdout
            outcome_many_decodes_all_uris_and_rejects_non_local_ones(runner + [binary], address)
            reply_uris_are_read_from_the_results_map_multiple_only(runner + [binary], address)
            for mode in ("save", "single", "folder"):
                for index, (_, _, expected) in enumerate(SAVE):
                    run_case(runner + [binary, mode], address, f"{mode}_{index}", expected)
                print(arch, len(SAVE), mode, "cases passed")
            for scenario, expected in cases.items():
                run_case(runner + [binary], address, scenario, expected)
            paths = [Path("/tmp/abc"), "/tmp/a b", b"/tmp/\xff\n"]
            for selection in (paths, None):
                with mock_portal(selection) as env:
                    result = subprocess.run(runner + [binary], env=env, capture_output=True,
                                            timeout=5, check=True)
                    assert result.stdout == b"\0".join(map(os.fsencode, selection or []))
            print(arch, len(cases) + 5 + len(OUTCOME_MANY) + 3, "portal cases passed")


if __name__ == "__main__":
    if len(sys.argv) == 3:
        serve(*sys.argv[1:])
    else:
        main()
