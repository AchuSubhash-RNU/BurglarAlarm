# Burglar Alarm — project website

A single-page showcase for the Arduino UNO + Java Swing burglar alarm.
Everything is in `index.html` (styles and scripts are inline), so there is
**no build step and no internet connection required**.

## Open it

Double-click `index.html`, or serve the folder:

```bash
cd website
python3 -m http.server 8000
# then open http://localhost:8000
```

## Media already included

| File | What it is |
|---|---|
| `media/photo-1.jpg` | Hardware photo — portrait, 720×1280 |
| `media/photo-2.jpg` | Java app screenshot — landscape, 1280×720 |
| `media/demo.mp4` | 26-second demo — 478×850, H.264 + AAC, 6.7 MB |
| `media/video-poster.jpg` | Still frame used as the video poster |

The page assumes **photo-1 = hardware** (hero) and **photo-2 = app screenshot**
(demonstration section). If your two photos are the other way round, simply
swap the files:

```bash
cd media
mv photo-1.jpg tmp.jpg
mv photo-2.jpg photo-1.jpg
mv tmp.jpg photo-2.jpg
```

…then swap the two `alt` strings and visible captions in the `gallery`
section of `index.html` so they still describe the right image.

### Replace a photo

1. Put the new image in `media/` (JPG or PNG, ~1600 px wide is plenty).
2. In `index.html`, update the `src`, `data-src`, `alt` and caption of the
   matching image — `photo-1.jpg` appears in the hero near the top,
   `photo-2.jpg` in the demonstration section. If the new image has a
   different shape, update the `width`/`height` attributes on the hero
   `<img>` (or remove them). For example:

```html
<img src="media/photo-2.jpg" alt="The Java Swing app showing the serial log and alarm state" loading="lazy">
```

Photos keep their natural aspect ratio, so portrait and landscape shots
both look right without cropping.

### Replace the video

1. Copy your clip over `media/demo.mp4` (H.264 MP4 plays in every modern
   browser).
2. Regenerate the poster from a frame you like:

```bash
ffmpeg -ss 3 -i media/demo.mp4 -frames:v 1 -q:v 2 media/video-poster.jpg
```

Change `-ss 3` to the number of seconds where the action is clearest.
The portrait player letterboxes the clip automatically, so no layout
changes are needed if the new video is landscape.

Until `demo.mp4` exists, the page shows a small "not found yet" note under
the player — it disappears automatically once the file is there.

## Update the code preview

The four source files are embedded near the bottom of `index.html` inside
`<script type="text/plain" id="src-...">` tags. They are hidden and only
read by the page's JavaScript.

If you change a `.java` or `.ino` file, re-paste its contents between the
matching tags:

| File | Block id |
|---|---|
| `burglar_alarm.ino` | `src-ino` |
| `BurglarAlarm.java` | `src-gui` |
| `Protocol.java` | `src-protocol` |
| `SerialConnection.java` | `src-serial` |

Do not touch the surrounding tags — only the text between them.
The line count in the header updates automatically.

## Downloadable source (for submission)

The `code/` folder contains real copies of the four source files, plus a
zip of all of them:

```
code/
├── burglar_alarm.ino
├── BurglarAlarm.java
├── Protocol.java
├── SerialConnection.java
└── burglar-alarm-source.zip
```

The **Download source** buttons under the code viewer link to these files,
so a marker can save them with one click. (If a browser merely *opens* a
file instead of downloading it when the page is opened via `file://`, use
the local server command from the top of this README.)

When you edit a source file, refresh the copies and the zip:

```bash
cd website
cp ../BurglarAlarm/burglar_alarm.ino ../BurglarAlarm/BurglarAlarm.java \
   ../BurglarAlarm/Protocol.java ../BurglarAlarm/SerialConnection.java code/
cd code
zip -q -j -FS burglar-alarm-source.zip burglar_alarm.ino BurglarAlarm.java Protocol.java SerialConnection.java
```

## Publish it (optional)

**GitHub Pages**

1. Push the `website` folder (or its contents) to a GitHub repository.
2. Settings → Pages → *Deploy from a branch* → pick the branch and `/root`
   (or `/docs` if you renamed the folder).
3. The site appears at `https://<user>.github.io/<repo>/`.

**University upload**

Zip the whole `website` folder (plus `media/`) and upload it. Opening
`index.html` directly works offline — code preview, tabs, copy button,
lightbox and video included.

## Page layout

The site is laid out as a short project report:

- **Hero** — title, badges, action buttons and the hardware photo
- **Contents** — jump links to each numbered section
- **01 Overview** — abstract, aims and key facts
- **02 System design** — input → controller → outputs diagram and the serial link
- **03 Hardware** — bill of materials and wiring note
- **04 Software** — class responsibilities, code viewer (4 tabs, copy, line numbers) and downloads
- **05 Demonstration** — demo video beside the app screenshot, with click-to-enlarge
- **06 Testing** — behaviour table, design note and sample serial session
- **07 Reproduction** — upload/run steps and the serial protocol table
