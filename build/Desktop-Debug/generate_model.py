import sys
from hy3dgen.shapegen import Hunyuan3DDiTFlowMatchingPipeline

def generate_model(image_path, output_path):
    pipeline = Hunyuan3DDiTFlowMatchingPipeline.from_pretrained("tencent/Hunyuan3D-2")
    mesh = pipeline(image=image_path)[0]
    mesh.export(output_path)

if __name__ == "__main__":
    if len(sys.argv) != 3:
        print("Usage: python generate_model.py <image_path> <output_path>", file=sys.stderr)
        sys.exit(1)
    image_path = sys.argv[1]
    output_path = sys.argv[2]
    generate_model(image_path, output_path)
