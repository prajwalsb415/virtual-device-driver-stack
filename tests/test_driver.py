import subprocess

def test_c_telemetry_stack():
    print("[Test Automation] Compiling and running C Driver Stack on macOS...")
    build = subprocess.run(["make"], capture_output=True, text=True)
    assert build.returncode == 0, f"Compilation failed: {build.stderr}"

    run = subprocess.run(["./driver_app"], capture_output=True, text=True)
    print(run.stdout)
    assert "Frame Valid!" in run.stdout
    assert "Engine Temp: 30 deg C" in run.stdout
    print("[SUCCESS] All virtual driver and verification test cases passed!")

if __name__ == "__main__":
    test_c_telemetry_stack()
