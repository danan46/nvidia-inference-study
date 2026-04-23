import torch
import time
from transformers import AutoTokenizer, AutoModelForCausalLM, BitsAndBytesConfig
from torch.profiler import profile, record_function, ProfilerActivity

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


def main():
    # load tokenizer and model
    tokenizer = AutoTokenizer.from_pretrained("gpt2")
    inputs = tokenizer("Hello, my dog is cute", return_tensors="pt").to("cuda")

    # FP32
    model = AutoModelForCausalLM.from_pretrained("gpt2").to("cuda").eval()
    for i, block in enumerate(model.transformer.h):
        model.transformer.h[i] = torch.compile(block)
    #Run inference wrapped in torch.profiler
    print(next(model.parameters()).device)  # should print: cuda:0
    component_activities = [ProfilerActivity.CPU, ProfilerActivity.CUDA]
    with profile(
        activities=component_activities,
        record_shapes=True
    ) as prof:
        with record_function("model_inference"):
            for _ in range(20):
                with torch.inference_mode():
                    model(**inputs)
                torch.cuda.synchronize()
    print(prof.key_averages().table(sort_by="cuda_time_total", row_limit=10))

if __name__ == "__main__":
    main()