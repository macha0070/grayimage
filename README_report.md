# Image Processing Experiment Report (画像処理実験レポート)

## 1. Overview (概要)
* This repository contains the implementation and results for basic image processing techniques in C.
  (本リポジトリは、C言語による画像処理の基礎技術の実装と結果をまとめたものです。)
* Analyzed data format: `YUV 4:2:2` images/videos.
  (分析対象データ: `YUV 4:2:2` フォーマットの画像/動画データ。)
* Implemented spatial filtering algorithms by extending the base `image_io_sample.c` program.
  (ベースとなる `image_io_sample.c` を拡張し、空間フィルタリングアルゴリズムを実装しました。)

## 2. Processed Algorithms and Image Analysis (実装したアルゴリズムと画像分析)

### 2.1. Basic Processing: Grayscale & Binarization (基本処理: グレースケールと2値化)
* **Outputs (出力例):** `out001.jpg`, `out002.jpg`, `out003.jpg`
  
  <img src="./images/out001.jpg" width="30%" /> <img src="./images/out002.jpg" width="30%" /> <img src="./images/out003.jpg" width="30%" />

* **Analysis (分析):** 
  * Converted to black-and-white images by setting chroma (Cb, Cr) signals to 128, leaving only luminance (Y).
    (色差信号に128を代入し、輝度情報のみを持つ白黒画像に変換しました。)
  * Applied binarization based on specific thresholds to eliminate textures and extract core shapes.
    (特定しきい値での操作により画像を2値化し、不要なテクスチャを排除して基本形状を抽出しました。)

### 2.2. Simple Edge Detection: Vertical & Horizontal (単純エッジ抽出: 縦方向・横方向)
* **Outputs (出力例):** `outtate001.jpg` (Vertical/縦), `outyoko2001.jpg` (Horizontal/横)
  
  <img src="./images/outtate001.jpg" width="45%" /> <img src="./images/outyoko2001.jpg" width="45%" />

* **Analysis (分析):**
  * Vertical filters highlight horizontally continuous edges, while horizontal filters highlight vertically continuous edges.
    (縦フィルタは横方向に連続するエッジを強調し、横フィルタは縦方向に連続するエッジを強調します。)
  * By taking simple differences, edges are extracted but it becomes highly susceptible to fine noise.
    (単純な差分を取るため輪郭は抽出されますが、微細なノイズも同時に拾いやすい傾向があります。)

### 2.3. Sobel Filter (ソーベルフィルタ)
* **Outputs (出力例):** `outSOBELtate001.jpg`, `outSOBELyoko001.jpg`
  
  <img src="./images/outSOBELtate001.jpg" width="45%" /> <img src="./images/outSOBELyoko001.jpg" width="45%" />

* **Analysis (分析):**
  * Applies smoothing in orthogonal directions alongside the first derivative.
    (一次微分と合わせて直交方向への平滑化を行います。)
  * Resulting edges are visibly thicker and clearer while effectively suppressing noise compared to simple edge detection.
    (単純な抽出と比較してノイズの影響が抑えられ、エッジがより太くはっきりと検出されています。)

### 2.4. Multi-directional Edge Detection: 4-way & 8-way (多方向エッジ抽出: 4方向・8方向)
* **Outputs (出力例):** `out4houkou001.jpg`, `out8houkou001.jpg`
  
  <img src="./images/out4houkou001.jpg" width="45%" /> <img src="./images/out8houkou001.jpg" width="45%" />

* **Analysis (分析):**
  * **4-Way Filter (4方向):** Extracts edges along the X/Y axes by calculating differences with surrounding top/bottom/left/right pixels.
    (上下左右のピクセルとの差分により、XY軸方向のエッジを同時に抽出しました。)
  * **8-Way Filter (8方向):** Includes diagonal pixels, allowing diagonal lines and curves to appear much smoother and more continuous than the 4-way filter.
    (斜め方向のピクセルをも加味することで、4方向に比べ斜線や曲線部がより滑らかで連続的に抽出されています。)

## 3. Conclusions (考察)
* Manipulating YUV components makes filtering the luminance (Y) drastically simpler than working with the RGB color model.
  (YUV画像を用いることで、RGBモデルに比べ輝度(Y)成分に対するフィルタ処理が極めて容易に行えることを確認しました。)
* Filter selection (e.g., Sobel vs. Laplacian variants) is highly dependent on the goal, balancing noise reduction and contour clarity.
  (ノイズ除去と輪郭抽出のバランスなど、目的に応じた適切なフィルタ(Sobelや8方向など)の選択が重要であることがわかりました。)
