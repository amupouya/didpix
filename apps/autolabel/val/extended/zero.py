"""Fixed prompt, ten-way zero-shot classification on Imagenette validation."""

import tarfile
from pathlib import Path

import numpy as np
from collect import SYNSETS
from heads import text_head
from PIL import Image
from runtime import session
from tokenizers import Tokenizer

NAMES = [
    "a tench fish",
    "an English springer spaniel",
    "a cassette player",
    "a chain saw",
    "a church",
    "a French horn",
    "a garbage truck",
    "a gas pump",
    "a golf ball",
    "a parachute",
]


def crop(image):
    w, h = image.size
    size = (w * 224 // min(w, h), h * 224 // min(w, h))
    image = image.convert("RGB").resize(size, Image.Resampling.BICUBIC)
    x, y = [round((side - 224) / 2) for side in size]
    image = np.asarray(image.crop((x, y, x + 224, y + 224)), np.float32) / 255
    return (
        (image - [0.48145466, 0.4578275, 0.40821073])
        / [0.26862954, 0.26130258, 0.27577711]
    ).transpose(2, 0, 1)


def unit(x):
    return x / np.linalg.norm(x, axis=1, keepdims=True)


def measure(src, provider):
    text_head()
    tok = Tokenizer.from_file(str(src / "tokenizer.json"))
    tok.enable_padding(pad_id=1)
    names = ["a photo of " + name + "." for name in NAMES]
    Path("terms.txt").write_text("\n".join(names) + "\n")
    tokens = np.int64([x.ids for x in tok.encode_batch(names)])
    terms = unit(
        session(src / "text_model", provider).run(None, {"input_ids": tokens})[0]
    )
    terms.tofile("terms.bin")
    vision = session(src / "vision_model", provider)
    images, targets, features = [], [], []

    def flush():
        features.append(unit(vision.run(None, {"pixel_values": np.float32(images)})[0]))
        images.clear()

    with tarfile.open(src.parent / "imagenette2-160.tgz", "r|gz") as archive:
        for entry in archive:
            p = Path(entry.name)
            if not entry.isfile() or p.suffix != ".JPEG" or p.parts[1] != "val":
                continue
            with Image.open(archive.extractfile(entry)) as photo:
                images.append(crop(photo))
            targets.append(SYNSETS.index(p.parent.name))
            if len(images) == 8:
                flush()
            if len(targets) % 500 == 0:
                print(len(targets), flush=True)
    if images:
        flush()
    x = np.concatenate(features)
    assert x.shape == (3925, 512) and np.isfinite(x).all()
    x.tofile("photos.bin")
    logits = x @ terms.T * 100
    np.savez("zero.npz", scores=logits, truth=targets)
    print(len(targets), np.mean(logits.argmax(1) == targets))
