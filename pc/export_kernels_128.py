"""The 9B's GPU kernels laid out for 16 cache blocks (128K positions; TQ_BLOCKS=16 in attn_tq.h),
written as kernels128.bin: the engine loads it instead of kernels.bin when a second block of GPU memory
makes room for 128K (chat/engine.c load_kernels). kernels.bin is not touched then.

Run: python export_kernels_128.py
"""
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import export_chat  # noqa: E402

if __name__ == "__main__":
    import tempfile
    with tempfile.TemporaryDirectory() as td:
        export_chat.OUT = Path(td)
        export_chat.CLANG = export_chat.CLANG + ["-DTQ_BLOCKS=16"]
        export_chat.export_kernels("chat_lab")
        (HERE.parent / "chat" / "assets_9b" / "kernels128.bin").write_bytes((Path(td) / "kernels.bin").read_bytes())
    print("-> chat/assets_9b/kernels128.bin (16 cache blocks: 128K)")
