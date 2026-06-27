import os
import sys
import platform
import urllib.request
import zipfile
import tarfile
from pathlib import Path

# Configuration
VENDOR_DIR = Path("vendor/include")
OS_NAME = platform.system().lower() # 'windows' or 'linux'

# List your dependencies here. For Qt6, we recommend using 'aqtinstall' via subprocess
# or downloading a precompiled zip if you have one hosted.
DEPENDENCIES = {
    # "windows": { "qt6": "url_to_qt6_windows.zip" },
    # "linux": { "qt6": "url_to_qt6_linux.tar.gz" }
}

def report_hook(count, block_size, total_size):
    if total_size > 0:
        percent = int(count * block_size * 100 / total_size)
        sys.stdout.write(f"\rDownloading... {percent}%")
        sys.stdout.flush()

def extract_file(filepath, dest_dir):
    print(f"\nExtracting {filepath.name} to {dest_dir}...")
    if filepath.name.endswith('.zip'):
        with zipfile.ZipFile(filepath, 'r') as zip_ref:
            zip_ref.extractall(dest_dir)
    elif filepath.name.endswith('.tar.gz'):
        with tarfile.open(filepath, 'r:gz') as tar_ref:
            tar_ref.extractall(dest_dir)

def setup_dependencies():
    print(f"Detected OS: {OS_NAME}")
    
    # Merge platform specific and 'all' dependencies
    os_deps = DEPENDENCIES.get(OS_NAME, {})
    if "all" in DEPENDENCIES:
        os_deps.update(DEPENDENCIES["all"])
        
    target_bin_dir = VENDOR_DIR
    target_bin_dir.mkdir(parents=True, exist_ok=True)
    
    for dep_name, url in os_deps.items():
        dep_dir = target_bin_dir / dep_name
        if dep_dir.exists():
            print(f"Dependency '{dep_name}' already exists at {dep_dir}. Skipping.")
            continue
            
        print(f"Fetching {dep_name} from {url}...")
        filepath_name = url.split('/')[-1]
        temp_file = target_bin_dir / filepath_name
        
        try:
            urllib.request.urlretrieve(url, temp_file, reporthook=report_hook)
            if filepath_name.endswith('.zip') or filepath_name.endswith('.tar.gz'):
                extract_file(temp_file, dep_dir)
                temp_file.unlink() # Cleanup archive file
            else:
                # For single files, just move it into place
                dep_dir.mkdir(parents=True, exist_ok=True)
                temp_file.rename(dep_dir / filepath_name)
            print(f"\nSuccessfully installed {dep_name}.")
        except Exception as e:
            print(f"\nFailed to download or extract {dep_name}: {e}")
            sys.exit(1)

if __name__ == "__main__":
    # Ensure script is run from project root
    if not Path("script").exists():
        print("Error: Please run this script from the project root directory (UnHumanStudio).")
        sys.exit(1)
        
    print("--- Starting UnHumanStudio Dependency Setup ---")
    setup_dependencies()
    print("--- Setup Complete ---")
