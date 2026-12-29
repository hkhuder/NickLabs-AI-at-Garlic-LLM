"""The 9B's GPU kernels laid out for 32 cache blocks (256K positions; TQ_BLOCKS=32 in attn_tq.h),
written as kernels256.bin: the engine loads it instead of kernels.bin when a second block of GPU memory
makes room for 256K (chat/engine.c load_kernels). kernels.bin is not touched then.

Run: python export_kernels_256.py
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
        export_chat.CLANG = export_chat.CLANG + ["-DTQ_BLOCKS=32"]
        export_chat.export_kernels("chat_lab")
        (HERE.parent / "chat" / "assets_9b" / "kernels256.bin").write_bytes((Path(td) / "kernels.bin").read_bytes())
    print("-> chat/assets_9b/kernels256.bin (32 cache blocks: 256K)")
