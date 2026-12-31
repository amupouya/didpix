"""Small ONNX heads for native replay of external features."""

import numpy as np
import onnx
from onnx import helper as H
from onnx import numpy_helper as N


def save(name, inputs, output, nodes, weights):
    def port(key, shape):
        return H.make_tensor_value_info(key, onnx.TensorProto.FLOAT, shape)

    graph = H.make_graph(
        nodes,
        name,
        [port(k, v) for k, v in inputs.items()],
        [port("out", output)],
        [N.from_array(np.asarray(value), key) for key, value in weights.items()],
    )
    model = H.make_model(graph, ir_version=9, opset_imports=[H.make_opsetid("", 17)])
    onnx.checker.check_model(model)
    onnx.save(model, name + ".onnx")


def text_head():
    save(
        "clip",
        {"in": [1, 1, 512, 1], "terms": [10, 512]},
        [1, 10],
        [
            H.make_node("Flatten", ["in"], ["features"], axis=1),
            H.make_node("Transpose", ["terms"], ["vocab"], perm=[1, 0]),
            H.make_node("MatMul", ["features", "vocab"], ["cosine"]),
            H.make_node("Mul", ["cosine", "scale"], ["out"]),
        ],
        {"scale": np.float32(100)},
    )


def point_head(table):
    save(
        "parts",
        {"in": [2048, 1]},
        [2048, 50],
        [
            H.make_node("Flatten", ["in"], ["row"], axis=0),
            H.make_node("Cast", ["row"], ["indices"], to=onnx.TensorProto.INT64),
            H.make_node("Gather", ["table", "indices"], ["dense"], axis=0),
            H.make_node("Flatten", ["dense"], ["out"], axis=2),
        ],
        {"table": table},
    )
