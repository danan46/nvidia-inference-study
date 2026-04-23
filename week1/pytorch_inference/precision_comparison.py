import torch
import time
from transformers import AutoTokenizer, AutoModel, AutoModelForCausalLM, BitsAndBytesConfig

def benchmark(fn, n=50, warmup=5):
    # warmup
    for _ in range(warmup):
        with torch.inference_mode():
            fn()
    # synchronize, start timer
    torch.cuda.synchronize()
    start = time.time()
    # run n times
    for _ in range(n):
        with torch.inference_mode():
            fn()
    # synchronize, stop timer
    torch.cuda.synchronize()
    end = time.time()
    # return average ms
    return (end - start) / n * 1000

def load_model(load_in_8bit=False):
    if load_in_8bit:
        bnb_config = BitsAndBytesConfig(load_in_8bit=True)
        return AutoModelForCausalLM.from_pretrained("gpt2", quantization_config=bnb_config, device_map="auto")
    else:
        return AutoModelForCausalLM.from_pretrained("gpt2")

def compile_model(model):
    return torch.compile(model)

def main():
    # load tokenizer and model
    tokenizer = AutoTokenizer.from_pretrained("gpt2")
    inputs = tokenizer("Hello, my dog is cute", return_tensors="pt").to("cuda")

    # FP32
    model = load_model().to("cuda").eval()
    for i, block in enumerate(model.transformer.h):
        model.transformer.h[i] = torch.compile(block)
    compiled_time_32 = benchmark(lambda: model(**inputs))
    vram_mb_32 = torch.cuda.memory_allocated() / 1e6

    # INT8
    model_8bit = load_model(load_in_8bit=True).eval()
    time_8 = benchmark(lambda: model_8bit(**inputs))
    vram_mb_8 = torch.cuda.memory_allocated() / 1e6

    print(f"FP32 compiled: {compiled_time_32:.2f} ms | VRAM: {vram_mb_32:.0f} MB")
    print(f"INT8 eager:    {time_8:.2f} ms | VRAM: {vram_mb_8:.0f} MB")

if __name__ == "__main__":
    main()