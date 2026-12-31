import onnxruntime as ort


def session(name, provider):
    opts = ort.SessionOptions()
    opts.intra_op_num_threads = opts.inter_op_num_threads = 1
    s = ort.InferenceSession(str(name.with_suffix(".onnx")), opts, providers=[provider])
    if s.get_providers()[0] != provider:
        raise RuntimeError(f"Could not activate {provider}")
    print(
        name,
        [(i.name, i.shape) for i in s.get_inputs()],
        [i.name for i in s.get_outputs()],
        flush=True,
    )
    return s
