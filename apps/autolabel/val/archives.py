"""Stream frozen Hugging Face images and typed masks without unpacking archives."""

import hashlib
import io
import tarfile
from pathlib import Path

import collect as inference
import cv2
import numpy as np
from PIL import Image


def pixels(bgr):
    return hashlib.sha256(
        np.asarray(bgr.shape, dtype="<u4").tobytes() + bgr.tobytes()
    ).hexdigest()


def decode(data):
    image = cv2.imdecode(
        np.frombuffer(data, np.uint8), cv2.IMREAD_COLOR | cv2.IMREAD_IGNORE_ORIENTATION
    )
    if image is None:
        raise ValueError("Unreadable image")
    return image


def voc_images(path, hashes):
    with tarfile.open(path, "r:") as tar:
        for entry in tar:
            if not entry.name.endswith(".jpg"):
                continue
            key = int(Path(entry.name).stem)
            if key in hashes:
                raise ValueError("Duplicate VOC ID")
            image = decode(tar.extractfile(entry).read())
            hashes[key] = pixels(image)
            if len(hashes) % 500 == 0:
                print(len(hashes), "VOC test images", flush=True)
            yield key, image


def voc_mask(data):
    """VOC RGB palette indices 15 (person) and 255 (void)."""
    with Image.open(io.BytesIO(data)) as mask:
        rgb = np.asarray(mask.convert("RGB"))
    small = cv2.resize(rgb, (256, 256), interpolation=cv2.INTER_NEAREST)
    result = np.zeros((256, 256), np.uint8)
    result[cv2.inRange(small, (192, 128, 128), (192, 128, 128)) > 0] = 1
    result[cv2.inRange(small, (224, 224, 192), (224, 224, 192)) > 0] = 255
    return result


def mask_images(path, hashes, labels):
    import pyarrow.parquet as pq

    for batch in pq.ParquetFile(path).iter_batches(batch_size=16, use_threads=False):
        for row in batch.to_pylist():
            bgr = decode(row["image"]["bytes"])
            hashes.append(pixels(bgr))
            labels.append(voc_mask(row["mask"]["bytes"]))
            if len(hashes) % 250 == 0:
                print(len(hashes), "VOC masks", flush=True)
            yield len(hashes), bgr


def imagenet(net, path, out):
    labels, hashes, logits, batch = [], [], [], []

    def flush():
        values = net.run(["output"], {"input": inference.normalize(np.stack(batch))})[0]
        if values.shape != (len(batch), 1000) or not np.isfinite(values).all():
            raise ValueError("Invalid ImageNet head")
        logits.append(values)
        batch.clear()

    with tarfile.open(path, "r|*") as tar:
        for entry in tar:
            name = Path(entry.name)
            if not entry.isfile() or name.suffix.lower() not in (".jpeg", ".jpg"):
                continue
            with Image.open(tar.extractfile(entry)) as photo:
                hashes.append(pixels(np.asarray(photo.convert("RGB"))[:, :, ::-1]))
                batch.append(inference.crop(photo))
            labels.append(int(name.parent.name))
            if len(batch) == 8:
                flush()
            if len(labels) % 1000 == 0:
                print(len(labels), "ImageNetV2", flush=True)
    if batch:
        flush()
    if not np.array_equal(np.bincount(labels), np.full(1000, 10)):
        raise ValueError("Expected ten samples per ImageNetV2 class")
    np.savez(
        out / "imagenet.npz",
        labels=labels,
        hashes=hashes,
        logits=np.concatenate(logits),
    )


def extract_masks(net, path, out):
    hashes, labels = [], []
    inference.segment_images(net, mask_images(path, hashes, labels), out / "masks.npz")
    if len(hashes) != 1449:
        raise ValueError("Incomplete VOC validation set")
    np.savez(out / "mask-labels.npz", hashes=hashes, labels=np.stack(labels))


def previous(inputs):
    """Match decoded pixels including shape. Byte metadata alone is not image identity."""
    seen = {pixels(bgr) for _, bgr in inference.images(inputs, 5000)}
    with tarfile.open(inputs / "imagenette2-160.tgz", "r|gz") as archive:
        for entry in archive:
            if entry.isfile() and entry.name.endswith(".JPEG"):
                seen.add(pixels(decode(archive.extractfile(entry).read())))
    return sorted(seen)
