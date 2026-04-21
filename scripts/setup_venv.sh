#!/usr/bin/env bash
set -euo pipefail

REPO_ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
VENV_DIR="$REPO_ROOT/.venv"

# PyTorch with CUDA — check your CUDA version first
nvidia-smi | grep "CUDA Version"

# Create venv if missing
if [ ! -d "$VENV_DIR" ]; then
  python3 -m venv "$VENV_DIR"
fi

# Activate venv
source "$VENV_DIR/bin/activate"

python -m pip install --upgrade pip

# PyTorch — cu121 wheels (compatible with CUDA 12.x drivers, including 12.2)
pip install torch torchvision torchaudio --index-url https://download.pytorch.org/whl/cu121

# Core packages for week 1
pip install transformers accelerate bitsandbytes
pip install fastapi uvicorn httpx
pip install matplotlib pandas rich tqdm

# Verify GPU is visible
python -c "import torch; print('CUDA:', torch.cuda.is_available(), '| GPU:', torch.cuda.get_device_name(0))"
