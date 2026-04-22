import torch
import time
from transformers import AutoTokenizer, AutoModel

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
    model_id = "distilbert-base-uncased"
    # load tokenizer and model
    tokenizer = AutoTokenizer.from_pretrained(model_id)
    model = AutoModel.from_pretrained(model_id)
    # move to cuda, eval mode
    model.to("cuda")
    model.eval()
    # create inputs
    inputs = tokenizer("Hello, my dog is cute", return_tensors="pt").to("cuda")
    # benchmark eager
    eager_time = benchmark(lambda: model(**inputs))
    # compile model
    compiled_model = torch.compile(model)
    # benchmark compiled
    compiled_time = benchmark(lambda: compiled_model(**inputs))
    # print results
    print(f"Eager:    {eager_time:.2f} ms")
    print(f"Compiled: {compiled_time:.2f} ms")
    print(f"Speedup:  {eager_time / compiled_time:.2f}x")

if __name__ == "__main__":
    main()