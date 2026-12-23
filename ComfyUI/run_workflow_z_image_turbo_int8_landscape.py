import json
from urllib import request
import random
from pathlib import Path
from PIL import Image

SERVER_ADDRESS = "127.0.0.1:8188"
API_URL = f"http://{SERVER_ADDRESS}/prompt"

BASE_DIR = Path(__file__).resolve().parent
JSON_FILE_PATH = BASE_DIR / "image_z_image_turbo_int8.json"
PNG_DIR = BASE_DIR / "png"
JPG_LIST = [
    {"DIR": BASE_DIR / "jpg_landscape", "SIZE": (1248, 832), "QUALITY": 75},
]


# 1. read JSON
def load_workflow(filepath):
    with open(filepath, "r", encoding="utf-8") as f:
        return json.load(f)


# 2. change parameters
filename_prefix = ""

poseList = list()
poseList.append(
    "She smiles gently and holds a small rectangular blackboard with both hands at chest height, level and facing the camera."
)
poseList.append(
    "She smiled warmly at the camera while holding up a small rectangular blackboard at a tilted angle above her head with one hand."
)
poseList.append(
    "She smiles at the camera and holds a small rectangular blackboard with both hands in front of her waist, keeping it level and facing forward."
)
poseList.append(
    "She stands comfortably facing the camera, holding a small rectangular blackboard close to her torso with both hands and keeping it square to the camera."
)
poseList.append(
    "She tilts her head slightly, smiles playfully at the camera while holding a small rectangular blackboard up next to her face with one hand."
)
poseList.append(
    "She stands beside a railing, facing the camera and holding a small rectangular blackboard with both hands at chest height, without resting it on the railing."
)
poseList.append(
    "She takes a small natural step forward while facing the camera, holding a small rectangular blackboard with both hands, level and steady."
)
poseList.append(
    "She stands facing the camera with one hand resting casually on her hip and holds a small rectangular blackboard with the other hand, angled slightly toward the camera so the writing remains readable."
)

promptList = list()
# 00:00 - 00:59
promptList.append(
    "Photorealistic portrait of a young asian woman outside Shibuya Station at midnight. [POSE] The board shows “[TIME]” in large white chalk handwriting, with tiny chalk stars in the corners. She wears a warm long coat, a knit scarf. The illuminated station façade and a quiet taxi lane appear behind her, with a few people heading home."
)
# 01:00 - 01:59
promptList.append(
    "Photorealistic portrait of a young asian woman standing at Shibuya Scramble Crossing after midnight. [POSE] The blackboard shows “[TIME]” in large white chalk handwriting, with small chalk stars in the corners. She wears a stylish dark coat, a warm scarf. The crossing is nearly empty, with glowing billboards, and reflective pavement."
)
# 02:00 - 02:59
promptList.append(
    "Photorealistic portrait of a young asian woman on a quiet stretch of Shibuya Center-gai after midnight. [POSE] The board displays “[TIME]” in large white chalk handwriting, with tiny chalk stars in the corners. She wears a fashionable oversized jacket. Colorful neon signs glow above closed storefronts, with a few distant pedestrians and a calm late-night atmosphere."
)
# 03:00 - 03:59
promptList.append(
    "Photorealistic portrait of a young asian woman near the taxi area outside Shibuya Station after midnight. [POSE] The board shows “[TIME]” in clear white chalk handwriting, with a small chalk moon drawing in one corner. She wears a long wool coat, a simple scarf. Sparse traffic and bright station lights create a quiet late-night city scene, reflective pavement."
)
# 04:00 - 04:59
promptList.append(
    "Photorealistic portrait of a young asian woman on a nearly empty street near Shibuya Station after midnight. [POSE] The board reads “[TIME]” in large white chalk handwriting, with a few tiny chalk stars. She wears a warm padded jacket, a knit scarf. The sky is deep blue before sunrise, with shop shutters and streetlights in the background."
)
# 05:00 - 05:59
promptList.append(
    "Photorealistic portrait of a young asian woman outside Shibuya Station just before sunrise. [POSE] The board shows “[TIME]” in large white chalk handwriting, with a small chalk rising-sun drawing. She wears a neat light trench coat, a soft scarf. A few early commuters arrive beneath the station lights as the sky turns pale blue."
)
# 06:00 - 06:59
promptList.append(
    "Photorealistic portrait of a young asian woman in Hachiko Square in soft morning light. [POSE] The board displays “[TIME]” in clear white chalk handwriting, decorated with small chalk sun rays in the corners. She wears a light spring coat, a blouse. The Hachiko statue and Shibuya Station entrance appear behind her in soft morning light, with a few commuters passing."
)
# 07:00 - 07:59
promptList.append(
    "Photorealistic portrait of a young asian woman beside Shibuya Scramble Crossing during the morning commute, streams of pedestrians, cool morning light and lively city energy. [POSE] The board shows “[TIME]” in large white chalk handwriting, with tiny chalk leaf drawings in the corners. She wears a smart casual jacket, blouse, suitable for a morning commute. Pedestrians cross in the background under cool morning light."
)
# 08:00 - 08:59
promptList.append(
    "Photorealistic portrait of a young asian woman on a sidewalk near a café by Shibuya Station in the morning. [POSE] The board displays “[TIME]” in clear white chalk handwriting, with small chalk coffee-bean drawings in the corners. She wears a light cardigan, a neat blouse. Morning commuters pass behind her, and café windows catch the daylight."
)
# 09:00 - 09:59
promptList.append(
    "Photorealistic portrait of a young asian woman at Miyashita Park in Shibuya in the morning. [POSE] The board reads “[TIME]” in large white chalk handwriting, with tiny chalk leaves in the corners. She wears a relaxed spring outfit: a light jacket, a simple top. Rooftop greenery and city buildings create a peaceful morning backdrop."
)
# 10:00 - 10:59
promptList.append(
    "Photorealistic portrait of a young asian woman outside Shibuya PARCO in the morning. [POSE] The board shows “[TIME]” in large white chalk handwriting, with small chalk star decorations. She wears a stylish modern outfit with a cropped jacket. Shibuya PARCO’s distinctive modern exterior and a few arriving shoppers appear in bright late-morning daylight."
)
# 11:00 - 11:59
promptList.append(
    "Photorealistic portrait of a young asian woman on Cat Street near Shibuya in the morning. [POSE] The board displays “[TIME]” in white chalk handwriting, with small chalk flower drawings in the corners. She wears a chic casual outfit: a tailored light jacket, a simple blouse. Boutique storefronts and stylish street details form a softly blurred background in gentle daylight."
)
# 12:00 - 12:59
promptList.append(
    "Photorealistic portrait of a young asian woman on Shibuya Center-gai at lunchtime. [POSE] The board shows “[TIME]” in large white chalk handwriting, with tiny chalk drawings of a sun and a lunch plate in the corners. She wears a bright, tasteful blouse, a light jacket. Busy pedestrians and restaurant signs fill the lively lunchtime street behind her."
)
# 13:00 - 13:59
promptList.append(
    "Photorealistic portrait of a young asian woman on an outdoor terrace near Shibuya Scramble Square at lunchtime. [POSE] The board displays “[TIME]” in white chalk handwriting, with a small chalk sun drawing in one corner. She wears a neat summer blouse. Shibuya rooftops and the crossing are visible in the distance under clear midday daylight."
)
# 14:00 - 14:59
promptList.append(
    "Photorealistic portrait of a young asian woman in the atmospheric lanes of Nonbei Yokocho. [POSE] The board shows “[TIME]” in large white chalk handwriting, with tiny chalk lantern drawings in the corners. She wears a refined casual outfit: a soft cardigan. Traditional little eateries and lanterns line the narrow lane in warm afternoon light."
)
# 15:00 - 15:59
promptList.append(
    "Photorealistic portrait of a young asian woman beside Shibuya Stream. [POSE] The board displays “[TIME]” in large white chalk handwriting, with small chalk leaf drawings in the corners. She wears a modern casual outfit with a light jacket, a simple top. The contemporary architecture and pedestrian walkway are lit by soft afternoon sunshine."
)
# 16:00 - 16:59
promptList.append(
    "Photorealistic portrait of a young asian woman on a tree-lined sidewalk near the Shibuya–Aoyama boundary. [POSE] The board reads “[TIME]” in white chalk handwriting, with small chalk leaf drawings in the corners. She wears an elegant autumn outfit: a light trench coat, a neat blouse. Stylish buildings and trees line the street in warm late-afternoon light."
)
# 17:00 - 17:59
promptList.append(
    "Photorealistic portrait of a young asian woman beside Shibuya Scramble Crossing. [POSE] The board displays “[TIME]” in large white chalk handwriting, with a tiny chalk setting-sun drawing in the corners. She wears a fashionable light coat, a scarf. Golden-hour sunlight casts long shadows across the busy crossing, while shop windows begin to glow."
)
# 18:00 - 18:59
promptList.append(
    "Photorealistic portrait of a young asian woman at a rooftop viewpoint near Shibuya Sky. [POSE] The board displays “[TIME]” in large white chalk handwriting, with small chalk star drawings in the corners. She wears an elegant long coat, a warm scarf. The Shibuya skyline glows beneath a colorful sunset, with city lights beginning to appear."
)
# 19:00 - 19:59
promptList.append(
    "Photorealistic portrait of a young asian woman in Hachiko Square. [POSE] The board shows “[TIME]” in clear white chalk handwriting, with small chalk star drawings in the corners. She wears a stylish navy coat, a soft scarf. The station lights are on, commuters meet nearby, and the magical hour of twilight, the sky takes on shades of purple and orange."
)
# 20:00 - 20:59
promptList.append(
    "Photorealistic portrait of a young asian woman on Shibuya Center-gai. [POSE] The board shows “[TIME]” in large white chalk handwriting, with small chalk stars in the corners. She wears a fashionable evening outfit: a fitted dark coat. Vivid neon signs, busy sidewalks, and lively nightlife create a colorful background. Keep her face and the board clearly lit."
)
# 21:00 - 21:59
promptList.append(
    "Photorealistic portrait of a young asian woman at Miyashita Park after dark. [POSE] The board displays “[TIME]” in clear white chalk handwriting, with tiny chalk moon and star drawings in the corners. She wears a long warm coat, a knit scarf. Illuminated walkways, rooftop greenery, and warm city lights create a relaxed evening background."
)
# 22:00 - 22:59
promptList.append(
    "Photorealistic portrait of a young asian woman outside Shibuya Stream at night. [POSE] The board shows “[TIME]” in large white chalk handwriting, with small chalk stars in the corners. She wears a stylish winter coat, a simple scarf. Modern architecture, softly glowing restaurant windows, and reflections on the pavement create a calm night scene."
)
# 23:00 - 23:59
promptList.append(
    "Photorealistic portrait of a young asian woman beside Shibuya Scramble Crossing at midnight. [POSE] The board displays “[TIME]” in large white chalk handwriting, with small chalk moon and star drawings in the corners. She wears a dark fashionable coat, a warm scarf. Fewer pedestrians cross beneath bright billboards, creating a dramatic late-night city glow."
)


def gen_prompt(wf, h, m):
    wf["57:3"]["inputs"]["seed"] = random.randint(0, 18446744073709551615)

    prompt = promptList[h]
    prompt = prompt.replace("[POSE]", poseList[((h * 60) + m) % poseList.__len__()])

    wf["9"]["inputs"]["filename_prefix"] = f"{filename_prefix}-{h:02d}-{m:02d}"
    wf["57:27"]["inputs"]["text"] = prompt.replace("[TIME]", f"{h:02d}:{m:02d}")
    # print(wf["57:27"]["inputs"]["text"])
    queue_prompt(wf)


# 3. queue ComfyUI
def queue_prompt(workflow_dict):
    payload = {"prompt": workflow_dict}
    data = json.dumps(payload).encode("utf-8")

    req = request.Request(
        API_URL, data=data, headers={"Content-Type": "application/json"}
    )

    with request.urlopen(req) as response:
        result = json.loads(response.read().decode("utf-8"))
        print(f"Queued Prompt ID: {result.get('prompt_id')}")


# 4. convert images to different sizes
def convert_image(h, m, files):
    for jpg_info in JPG_LIST:
        output_path = jpg_info["DIR"] / f"{h:02d}/{m:02d}"
        Path(output_path).mkdir(parents=True, exist_ok=True)

    for file in files:
        missing_file = False
        for jpg_info in JPG_LIST:
            jpg_path = jpg_info["DIR"] / f"{h:02d}/{m:02d}" / f"{file.stem}.jpg"
            missing_file = missing_file or not jpg_path.exists()

        if missing_file:
            print(f"converting: {file.name}")
            img = Image.open(file)
            for jpg_info in JPG_LIST:
                jpg_path = jpg_info["DIR"] / f"{h:02d}/{m:02d}" / f"{file.stem}.jpg"
                if not jpg_path.exists():
                    resized_img = img.resize(jpg_info["SIZE"]).convert(
                        "RGB"
                    )  # Resize the image to the specified size
                    resized_img.save(
                        jpg_path, "JPEG", quality=jpg_info["QUALITY"]
                    )  # Save the resized image as JPEG
                    resized_img.close()
            img.close()


if __name__ == "__main__":
    wf = load_workflow(JSON_FILE_PATH)
    filename_prefix = wf["9"]["inputs"]["filename_prefix"] + "_landscape"
    wf["57:13"]["inputs"]["width"] = 1248
    wf["57:13"]["inputs"]["height"] = 832

    # loop enqueue all minutes
    for m in range(0, 60):
        for h in range(0, 24):
            file_pattern = f"{filename_prefix}-{h:02d}-{m:02d}*.png"
            files = list(PNG_DIR.glob(file_pattern))
            if len(files) > 0:
                convert_image(h, m, files)
            else:
                # print(f"no files found for {file_pattern}")
                gen_prompt(wf, h, m)
