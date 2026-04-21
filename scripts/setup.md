# Environment Setup — WSL2 Ubuntu

## Prerequisites (Windows side — do this first)

1. Install the **latest NVIDIA driver for Windows** (the driver, not CUDA)
   - Download: https://www.nvidia.com/drivers
   - WSL2 uses the Windows driver directly — do NOT install a separate Linux driver inside WSL

2. Ensure you are on WSL2, not WSL1:
```powershell
# Run in PowerShell (Windows)
wsl --set-default-version 2
wsl --list --verbose     # check VERSION column shows 2
```

---

## Step 1 — Verify GPU is visible in WSL2

```bash
nvidia-smi
# Should print your GPU model, driver version, CUDA version.
# If this fails: update your Windows NVIDIA driver first.
```

---

## Step 2 — Install CUDA Toolkit inside WSL2

```bash
# Ubuntu 22.04 / 24.04
wget https://developer.download.nvidia.com/compute/cuda/repos/ubuntu2204/x86_64/cuda-keyring_1.1-1_all.deb
sudo dpkg -i cuda-keyring_1.1-1_all.deb
sudo apt-get update
sudo apt-get -y install cuda-toolkit-12-4

# Add CUDA to PATH
echo 'export PATH=/usr/local/cuda/bin:$PATH' >> ~/.bashrc
echo 'export LD_LIBRARY_PATH=/usr/local/cuda/lib64:$LD_LIBRARY_PATH' >> ~/.bashrc
source ~/.bashrc

# Verify
nvcc --version
```

---

## Step 3 — Install Miniconda

```bash
wget https://repo.anaconda.com/miniconda/Miniconda3-latest-Linux-x86_64.sh
bash Miniconda3-latest-Linux-x86_64.sh -b
~/miniconda3/bin/conda init bash
source ~/.bashrc
```

---

## Step 4 — Create the study conda environment

```bash
conda create -n inference python=3.11 -y
conda activate inference

# PyTorch with CUDA 12.4
pip install torch torchvision torchaudio --index-url https://download.pytorch.org/whl/cu124

# Core inference frameworks
pip install vllm
pip install "sglang[all]"
pip install triton

# Quantization and model utilities
pip install transformers accelerate bitsandbytes autoawq
pip install onnx onnxruntime-gpu

# Serving and benchmarking
pip install fastapi uvicorn httpx aiohttp
pip install locust        # load testing

# Dev utilities
pip install matplotlib pandas rich tqdm ipython

# Verify CUDA is available in PyTorch
python -c "import torch; print('CUDA:', torch.cuda.is_available(), '| Version:', torch.version.cuda, '| GPU:', torch.cuda.get_device_name(0))"
```

---

## Step 5 — Install Nsight Systems (profiler)

```bash
sudo apt-get install -y nsight-systems-2024.4

# Verify
nsys --version

# Basic profiling usage:
# nsys profile --stats=true python your_script.py
# nsys profile --output report ./your_cuda_binary
```

---

## Step 6 — C++ build tools (for CUDA kernel exercises)

```bash
sudo apt-get install -y build-essential cmake
# g++ and nvcc are your main compilers

# Compile a .cu file:
# nvcc -o vector_add vector_add.cu
# Compile with optimization:
# nvcc -O3 -arch=sm_89 -o matmul matmul.cu   (sm_89 = Ada Lovelace / RTX 4090)
# nvcc -O3 -arch=sm_80 -o matmul matmul.cu   (sm_80 = Ampere / A100)
```

---

## Step 7 — Git + SSH for GitHub

```bash
git config --global user.name "Your Name"
git config --global user.email "your@email.com"

# Generate SSH key
ssh-keygen -t ed25519 -C "your@email.com"
cat ~/.ssh/id_ed25519.pub
# Add this to: GitHub → Settings → SSH and GPG keys → New SSH key

# Test connection
ssh -T git@github.com

# Clone your repo
git clone git@github.com:YOUR_USERNAME/nvidia-inference-study.git
```

---

## Step 8 — Daily workflow

```bash
# Every session start
cd nvidia-inference-study
conda activate inference
git pull

# Every session end
git add .
git commit -m "W1D1: memory_leak.cpp + cache locality benchmark"
git push
```

---

## Portability — moving to another machine

```bash
# On current machine: export environment
conda activate inference
pip freeze > requirements.txt

# On new machine:
# 1. Follow steps 1-3 (driver + CUDA + conda)
# 2. Clone the repo (your requirements.txt is versioned in git)
conda create -n inference python=3.11 -y
conda activate inference
pip install -r requirements.txt
```

---

## WSL2 tips

- Access Windows files from WSL: `/mnt/c/Users/YourName/...`
- Access WSL files from Windows Explorer: type `\\wsl$` in the address bar
- For best I/O performance, keep your repo **inside WSL** (`~/`) not on `/mnt/c/`
- VS Code with the "WSL" extension gives you a native Linux dev experience from Windows
