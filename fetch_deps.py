import os
import sys
import subprocess
import urllib.request
import tarfile
import shutil

VENDOR_DIR = os.path.join(os.path.dirname(os.path.abspath(__file__)), "UHS", "vendor")
AQT_VENV_DIR = os.path.join(os.path.dirname(os.path.abspath(__file__)), ".aqt_venv")

def run_cmd(cmd, cwd=None):
    print(f"Running: {cmd}")
    subprocess.check_call(cmd, cwd=cwd, shell=True)

def setup_aqt():
    if not os.path.exists(AQT_VENV_DIR):
        print("Setting up virtual environment for aqtinstall...")
        run_cmd(f"{sys.executable} -m venv {AQT_VENV_DIR}")
        
    pip_exe = os.path.join(AQT_VENV_DIR, "bin", "pip")
    if os.name == "nt":
        pip_exe = os.path.join(AQT_VENV_DIR, "Scripts", "pip")
        
    run_cmd(f"{pip_exe} install aqtinstall")

def fetch_qt6(version="6.8.0"):
    print(f"Fetching Qt {version}...")
    setup_aqt()
    
    aqt_exe = os.path.join(AQT_VENV_DIR, "bin", "aqt")
    if os.name == "nt":
        aqt_exe = os.path.join(AQT_VENV_DIR, "Scripts", "aqt")
        
    os.makedirs(os.path.join(VENDOR_DIR, "Qt6"), exist_ok=True)
    
    # We fetch for linux desktop (gcc_64). For Windows it would be 'windows desktop msvc2019_64' etc.
    # Note: To make this completely cross-platform, we auto-detect OS.
    host_os = "linux"
    arch = "linux_gcc_64"
    if sys.platform == "win32":
        host_os = "windows"
        arch = "win64_mingw" # or msvc2019_64 depending on user's compiler
        
    cmd = f"{aqt_exe} install-qt {host_os} desktop {version} {arch} --outputdir {os.path.join(VENDOR_DIR, 'Qt6')}"
    run_cmd(cmd)
    print("Qt6 fetched successfully.")

def fetch_vulkan_headers(version="v1.3.296"):
    print(f"Fetching Vulkan Headers {version}...")
    vk_dir = os.path.join(VENDOR_DIR, "Vulkan-Headers")
    if os.path.exists(vk_dir):
        print("Vulkan Headers already exist.")
        return
        
    url = f"https://github.com/KhronosGroup/Vulkan-Headers/archive/refs/tags/{version}.tar.gz"
    tar_path = os.path.join(VENDOR_DIR, "vulkan_headers.tar.gz")
    
    os.makedirs(VENDOR_DIR, exist_ok=True)
    urllib.request.urlretrieve(url, tar_path)
    
    with tarfile.open(tar_path, "r:gz") as tar:
        tar.extractall(path=VENDOR_DIR)
        
    os.remove(tar_path)
    
    extracted_folder = os.path.join(VENDOR_DIR, f"Vulkan-Headers-{version.lstrip('v')}")
    os.rename(extracted_folder, vk_dir)
    print("Vulkan Headers fetched successfully.")

if __name__ == "__main__":
    print("Starting dependency fetch process...")
    # Fetch Vulkan Headers
    fetch_vulkan_headers()
    
    # Fetch Qt6
    # Note: Using 6.8.0 LTS as recommended for stable Vulkan support
    fetch_qt6("6.8.0")
    
    print("All dependencies fetched into vendor/ directory successfully!")
