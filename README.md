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
* **Analysis (分析):** 
  * Converted to black-and-white images by setting chroma (Cb, Cr) signals to 128, leaving only luminance (Y).
    (色差信号に128を代入し、輝度情報のみを持つ白黒画像に変換しました。)
  * Applied binarization based on specific thresholds to eliminate textures and extract core shapes.
    (特定しきい値での操作により画像を2値化し、不要なテクスチャを排除して基本形状を抽出しました。)

### 2.2. Simple Edge Detection: Vertical & Horizontal (単純エッジ抽出: 縦方向・横方向)
* **Outputs (出力例):** `outtate001.jpg` (Vertical/縦), `outyoko2001.jpg` (Horizontal/横)
* **Analysis (分析):**
  * Vertical filters highlight horizontally continuous edges, while horizontal filters highlight vertically continuous edges.
    (縦フィルタは横方向に連続するエッジを強調し、横フィルタは縦方向に連続するエッジを強調します。)
  * By taking simple differences, edges are extracted but it becomes highly susceptible to fine noise.
    (単純な差分を取るため輪郭は抽出されますが、微細なノイズも同時に拾いやすい傾向があります。)

### 2.3. Sobel Filter (ソーベルフィルタ)
* **Outputs (出力例):** `outSOBELtate001.jpg`, `outSOBELyoko001.jpg`
* **Analysis (分析):**
  * Applies smoothing in orthogonal directions alongside the first derivative.
    (一次微分と合わせて直交方向への平滑化を行います。)
  * Resulting edges are visibly thicker and clearer while effectively suppressing noise compared to simple edge detection.
    (単純な抽出と比較してノイズの影響が抑えられ、エッジがより太くはっきりと検出されています。)

### 2.4. Multi-directional Edge Detection: 4-way & 8-way (多方向エッジ抽出: 4方向・8方向)
* **Outputs (出力例):** `out4houkou001.jpg`, `out8houkou001.jpg`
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

---

## 元の実験課題説明 (Original Assignment)

# I.S. 画像処理実験

## 1 実験背景・目的
近年，様々な場面で画像撮影をして，活用する機会がある．そこで，画像の性質，画像処理の仕組みなど基礎技術を理解しておくことは，必要不可欠である．これらを鑑みて，画像処理の基礎技術の習得を目的とした実験を行う．

### 1.1 画像の性質
画像として，静止画像と動画像がある．静止画像を時間的に拡張したものを動画像として捉えることができるが，本実験では静止画像のみを扱うこととする．一般的にデジタル画像（ここでは静止画像とする）は，画素の集合として扱われ，画素ごとに色空間の情報をデジタル情報として表現される．また，ある画素においてその近傍画素情報との相関が高いことが知られており，空間的な画素予測の方法 (単純には，差分情報を利用) を用いることで，膨大な情報を圧縮することが可能となる．

我々が扱うデジタル画像は大きく非圧縮情報と圧縮情報に分けられる．殆どの場合で後者の情報を使う場合が多いが，画像の性質を理解する上で，原画像を利用してデータ構造を理解しておく必要がある．非圧縮情報として提供される画像情報を扱う前に，デジタル画像はどのように構成されているかを考えてみよう．

まずデジタル画像は基本的に RGB 信号から構成される (光の三原色) のが基本であるが，TV で利用されてきた観点から，輝度と色差信号からなる伝送三原色を利用する．前者の色空間を RGB 色空間と呼び，後者の例として YCbCr 色空間が知られている．両者の色空間は線形変換で得られる．加えて，各信号情報をデジタル情報で表現する際，信号強度に対応したビット精度で表す．例えば，8 ビット精度の場合，0～255 の範囲の整数値で表現する．勿論，10 ビット精度の場合は，0～1023 の整数で表現できる．これまで一般的に扱われているビット精度として，本実験では 8 ビット精度で扱うこととする．

また，RGB 色空間に対して，YCbCr 色空間では，画素のすべての情報を扱うわけではなく，RGB 色空間 4:4:4 比率に相当するデータに対して，YCbCr 色空間 4:2:2 あるいは，4:2:0 色差フォーマットを利用する．サンプリング位置の比較を図 1 に示す．簡単には，4:2:2 の場合 2 個の輝度信号に対して，各 1 個の色差信号で共有して利用することとなる．

**(図 1: サンプリング位置の比較 (4:4:4 vs 4:2:2) - 省略)**

### 1.2 画像フォーマットの定義
次に，各信号をデータに保存するのに際して，どのような順にデータ化されているかを理解する必要がある．ここで用いられるのがラスタースキャンと呼ばれるスキャン順であり，ブラウン管時代の TV やスキャナなどで用いられてきたスキャンであり，画像の左上を基準として，横方向に上段から順に画素を操作し，右下までのスキャン順に 2 次元データの 1 次元化を行う．この順が暗黙のデータ順として利用される．

yuv ファイルは，8 ビット精度，ラスター順の構造からなり，Y 信号に続いて，Cb 信号 Cr 信号で表現したバイナリファイルや，YCbYCrYCbYCr... のバイナリファイルや，UYVYUYVY...(CbYCrYCbYCr...) のバイナリファイルとして定義されている．今回の yuv ファイルは，3 番目の情報を用いる．(Y=Y, U=Cb, V=Cr で表現して，yuv ファイルと呼ばれる．) ラスタースキャンを図 2 に示す．

なお，色差信号 (Cb,Cr) は実際は正負の値を取るが，データ保存する際に，-128～127 のデータを 0～255 にシフトして保存されている．今回の C 言語による画像処理では，8 ビットで扱いやすい unsigned char を利用する．原画像を扱う際，ファイルフォーマットにより，そのデータ順が示されているので，注意して利用する必要がある．

ここで，もし白黒画像 (濃淡あり) を扱う場合は，Y 信号 (輝度信号) のみを扱えばよいことを意味し，白黒 2 値画像 (濃淡なし) の場合は，まずは画像の 2 値化の処理が必要となる．

今回の実験で使用するデータは，YCbCr 色空間 4:2:2 色差フォーマット (一画素当たり，16 ビット)，ラスタースキャンデータ (CbYCrYCbYCr... の 1 次元データ) を用いる．

---

## 2 実験
本実験は，Linux を利用した C 言語による画像処理実験である．使用データ，参考プログラムなどは，すべて使用する PC 内の Linux 環境においてあるので，それらを利用して実験を開始すること． 但し，作成したプログラムや生成した結果画像は，一旦，使用 PC(サーバ) から自分の PC にダウンロードして，実験レポートを作成すること．

### 2.1 使用環境
作業ディレクトリ (フォルダ)(以下，ディレクトリ) を決めて (既存のディレクトリを利用するか，新しくホームディレクトリ内に作成)，以下，作業ディレクトリを
`ホームディレクトリ/work/`
として，作業ディレクトリ内の参考プログラムを利用して課題用のプログラムを作成し，本画像処理実験により入力画像から出力画像を生成することを想定して説明する．なお，ホームディレクトリとはログインディレクトリ (ログインした際のディレクトリ) を指す．

### 2.2 使用データ
使用データとして図 3 に示すテスト画像 (以下，原画像) を 3 枚利用する．これらの画像は，800×400 画素の yuv データである．

原画像は，`ホームディレクトリ/work/original/` のディレクトリに `photo001.yuv`, `photo002.yuv`, `photo003.yuv` というファイル名で 3 つ置いてある．

ターミナルアプリケーション (Windows であれば Tera Term でサーバにログインして) からコマンドライン上で，

```bash
$> cd
$> cd work/original/
$> ls
```

と入力する．上記 `original/` というディレクトリ内に，3 つの yuv 画像があることが確認できる．

### 2.3 サンプルプログラムと参考となる図作成用ファイル
サンプルプログラムは，ホームディレクトリ内の work ディレクトリの下に置いてある．作業ディレクトリ内のファイルは

```bash
$> cd
$> cd work/
$> ls
```

とすれば，以下が表示される．

- Makefile
- gra01.plt
- image_io_sample.c
- img_hyouji.sh
- img_jpeghenkan.sh
- original/
- out/
- outjpg/
- samplehindo.dat

繰り返しになるが，ここではプログラムを作成するディレクトリをホームディレクトリの下の `work/` のディレクトリとしている．

自分の現作業しているディレクトリ (カレントディレクトリ) がわからなくなったら，

```bash
$> pwd
```
と入力するか，再度，
```bash
$> cd
$> cd work/
$> ls
```

と入力して，ファイルを確認するとよい．

なお，前項の画像を表示するツールとして，X ウィンドウ上で yuv 画像を表示可能なツール (`img_hyouji.sh`) を用意しているが，生憎，コマンドプロンプト上では対応していないので表示することはできない．

今回は，`img_jpeghenkan.sh` の画像変換ツールを利用し，yuv 画像から jpeg 画像への変換を行う．

使い方 (構文) は，
```bash
$> img_jpeghenkan.sh yuv画像ファイル名 jpeg画像ファイル名
```

であり，実際は
```bash
$> img_jpeghenkan.sh original/photo001.yuv out/ophoto001.jpg
```
のように使う．

### 2.4 実験方法
与えられた原画像 (バイナリファイル: `photo001.yuv`, `photo002.yuv`, `photo003.yuv`) に対して，画像入出力のサンプルファイルを参考にして，画像処理プログラムを作成しなさい．また，生成画像を確かめよ．ただし，各処理アルゴリズムの概要を簡単に文章でも示すこと．

(a) **白黒画像 (濃淡あり) 画像を生成**し，その結果画像を示せ．なお，輝度信号のみを扱うために，出力画像では色差信号を 0 とする．すなわち，画像出力する際は，128 シフトした値とする．
(b) **2 値画像を生成**し，その結果画像を示せ．ただし，しきい値として，輝度値 96, 128, 160 の 3 種類を用意し，それぞれ作成した 2 値画像について考察せよ．特に，しきい値に対して，どのように出力画像が変化するかについて考察せよ．ただし，2 値化の際，黒を輝度値 0 とし，白を輝度値 255 として作成するとよい．
(c) 与えられた原画像の中から一つ選び，その画像の輝度および各色差の頻度分布 (ヒストグラム) を `gnuplot` を利用してグラフ化 (画像) し，その結果を示せ．ただし，横軸を輝度値 (0～255 の整数)，色差値 (-128～127 の整数) とし，その頻度を縦軸として作成すること．頻度データ例として，`samplehindo.dat` ファイルへ出力した場合で，参考資料を見ること．
(d) 原画像 3 つに対して，各信号成分 (輝度，色差) の平均値，分散値を求め，表で示せ．ただし，小数点以下 2 桁で求めること．

**上記，出力した結果について，出力した画像から何が得られたかの考察を必ず加えること．**

---

---

## 4 参考情報

### 4.1 gnuplot 利用例
Linux 上で gnuplot を利用してグラフを作成する．gnuplot は，X 上で表示する，あるいは，画像ファイルとして出力できるグラフツールである．データファイルと，データファイルを読み込む設定ファイルを利用するのが一般的である．利用例を示すので，参考にしてグラフを作成すること．頻度用のデータファイル (元の `samplehindo.dat` は予め作成したデータであり，新たに作成し直す必要あり) は，C 言語によるプログラムで出力すること．

gnuplot は，次に示すような plt ファイル (`gra01.plt`) (ファイル名は何でも可) を作成し，そのファイル名を第一引数として与えると，plt ファイル内に記述されている出力形式に従って出力ファイル名で図が出力される．

```bash
$> gnuplot gra01.plt
```

により，ここでは `samplehindo.jpg` ファイルが出力される．

`gra01.plt` の例を次に示す。

```gnuplot
set terminal jpeg
set output "samplehindo.jpg"
set format x "%2g"
set format y "%4g"
set xlabel "Luminance Value"
set ylabel "Frequency"
set xrange [0:300]
set yrange [0:5000]
set xtics 0,20,300
set ytics 0,1000,10000
set grid
set nokey
set style line 24 lt 4 lw 0.5 pt 1 ps 0.3
#plot "./samplehindo.dat" title "histogram" with linespoints pt 7
plot "./samplehindo.dat" title "histogram" with impulses
```

`#`はコメントアウト記号を意味し，その右にある行末までの文字を無視する．下部の `plot` が実際にグラフを表示している。また、指定したデータファイルを読み込み、形式にしたがったグラフを表示できる。折れ線、棒グラフなどを表示可能である。jpg ファイルとして出力し，その画像データを他のアプリケーションで利用する．jpg 出力がうまくできない場合は，png 出力に変更してみてください．また，データファイル (ここでは，`samplehindo.dat`) の作成方法は，2 次元データの場合，x 軸値 y 軸値のように，横にスペースを空けて行ごとのデータとして作成すること．

例えば，x 軸 0～100 の数字に対して，表示したい場合は 101 行の x y のファイルを作成する．
```
0 10
1 8
...
100 10
```

### 4.2 C 言語コンパイル用 Makefile のサンプル
C プログラムを作成，動作させるために，簡単な `Makefile` を用意した．プログラム名 `sample01.c` を作成し (`image_io_sample.c` をコピー)，実行ファイル名を `sample01` とした場合の例を次に示す．各課題で別ファイルで作成した場合，PROGRAM, SRC, OBJ に記述されているファイル名を変更すること．

使用方法の例を次に示す．

```bash
$> make
$> ./sample01 original/photo001.yuv out/01_out001.yuv
```

1,2 行目が実行ファイルを作成して，画像出力する場合を，3 行目は作成した画像 (yuv) をそのまま表示する場合，4 行目は作成した画像 (yuv) を jpeg 画像に変換する場合を示している．3,4 行目についての詳細は後述する．なお，入力データ用，出力データ用ディレクトリがない場合，読み込み，書き込みエラーとなるのでディレクトリがあるか必ず確認しておくこと．

```makefile
#
# Makefile
#
CFLAGS = -O2
LDLIBS = -lm
CC = gcc
PROGRAM = sample01
SRC = sample01.c
OBJ = sample01.o

all: $(PROGRAM)

$(PROGRAM): $(OBJ)
	$(CC) -o $@ $(OBJ) $(LDLIBS)

clean:
	rm -f *.o $(PROGRAM) a.out core* out* gmon.out *.bak *~
```

### 4.3 作成した画像ファイル (yuv) の表示確認方法 (今回は使えない)
基本的に，コマンドライン上で直接入力しても良いが，簡易なスクリプトを用意した．作業ディレクトリで，`./img_hyouji.sh filename.yuv` で表示するツールを用意した．そのスクリプトの内容について概説する．

`display -size $SIZE (途中) RGB -depth 8 $1`

display は ，ImageMagick の表示ツールであり，`img_hyouji.sh` の第一引数の入力 yuv 画像ファイル名が $1 で与えられ，その間がオプションである．後述する `less img_hyouji.sh` で中身を表示してみると良い．

### 4.4 作成した画像ファイル (yuv) の jpeg 変換
レポートに出力結果を貼るために，yuv ファイルから jpeg ファイル変換が必要である．基本的に，コマンドライン上で直接入力しても良いが，前に述べたが簡易なスクリプトを用意した．プログラム作成ディレクトリで，`./img_jpeghenkan.sh` で変換する例を示している．

作業ディレクトリで，
```bash
./img_jpeghenkan.sh filename1.yuv filename2.jpg
```
で変換する．

そのスクリプトの内容について一部説明する．
`convert -size $SIZE (途中略) $1 $2`

convert は ，ImageMagick の変換ツールであり，`img_jpeghenkan.sh` の第一引数の入力 yuv 画像ファイル名が $1 で与えられ，第二引数の出力 jpeg 画像ファイル名が $2 で与えられる．前節と同様に，`less img_jpeghenkan.sh` で中身を表示してみると良い．

### 4.5 Linux コマンド
本実験で利用する Linux コマンド (ターミナルアプリケーション上でコマンド入力) の例をいくつか示しておく．

- `ls`: ディレクトリ内のファイル，ディレクトリリストを標準出力する．
- `less filename`: filename のファイルのテキストデータをスクロール付きで標準出力する．
- `mkdir dirname`: dirname のディレクトリを新しく作成する．削除する場合は，`rmdir dirname` である．
- `cd dirname` 或いは `cd`: ディレクトリを移動する．引数がない場合は，ホームディレクトリに移動し，引数がある場合は，そのディレクトリに移動する．
- `gedit filename`: filename のファイルをテキストエディタ (gedit) で編集する．
- `cp filenamemoto filename2`: filenamemoto を filename2 にコピーする．
- `mv filenamemoto filename2`: filenamemoto から filename2 にファイル名を変更する．
- `rm filename`: filename のファイルを削除する．

### 4.6 画像入出力サンプルプログラム (C プログラム)

([C source code extracted to image_io_sample.c])

上記にサンプルプログラムを示した．C 言語によるプログラムに慣れていない人もいると思うので，今回の実験に必要な部分については講義内で概説するとともに，以下の文章を参考にすること．

簡単にプログラムについて概説する．
まずはじめに，前述したが make を使って実行ファイル `sample01` を作成した場合の使用例を再度示す．

```bash
$> make
$> ./sample01 original/photo001.yuv out01/out001.yuv
```

本プログラムは，引数 2 つで構成され，第 1 引数を入力画像ファイル名，第 2 引数を出力画像ファイル名としている．

プログラムの処理及び作成の流れに沿って示す．

1. 入出力画像用の記憶する配列として，`rimage`, `oimage` を宣言している．ただし，画像はメモリ領域を必要とするため，`malloc()` 関数を使ってメモリ確保を行っているが，本実験では `rimage` 配列に入力画像が，`oimage` 配列に出力画像が格納されていると考えるだけで構わない．
2. 具体的には，入力画像を `ReadFile8()` 関数を用いて `rimage[][][]` の配列データに読み込み，出力画像を `oimage[][][]` の配列データとして扱い，最後に，`WriteFile8()` 関数で出力している．入出力含めて，`unsigned char` のデータ (正の整数 8bit) で扱っていることに注意が必要である．原画像のバイナリデータは 1 次元データであるが，視覚的に捉えやすくするために，配列を用いた 3 次元データとしている．最初の配列は，輝度信号と 2 つの色差信号を意味し，続いて，垂直，水平方向の画素位置を示している．
3. 輝度信号は 0～255 の整数値であるが，色差信号は正負の整数値を取るため，色差信号は 128 シフトして扱う必要がある．(unsigned char を利用しているため) 従って，今回の実験で 2 値化やグレースケール画像のように輝度信号のみを扱う場合は，実際の色差信号を 0 として扱う (色差信号なしとする) ために，128 を色差信号配列の値として代入すれば白黒画像として扱うことができる．
4. `oimage[][][]` に出力されたデータは，上記に示したように `WriteFile8()` 関数によって出力されるので，プログラムのはじめに `wfile` のファイル名 (yuv ファイル) で出力されることに注意が必要である．
5. 次に，ヒストグラムを求めるには，`rimage[][][]` を利用し，輝度値，あるいは，色差値に対する頻度を調べれば，容易に出力できる．無論，頻度を格納するための変数を用意して，その値をカウントアップすることである数値の頻度値は求めることができる．
6. 頻度データの出力方法として，プログラム内でデータのファイル出力を記述しても良いが，今回は最も簡易な方法として，
   ```bash
   $> ./sample01 inputfile outputfile > hindo01.dat
   ```
   のように，プログラム動作の最後に `> hindo01.dat` を付けると，標準出力をそのままファイルに出力することができる．出力データの形式 (x,y の列と行構成) は前述の項目を参考にすること．また，`printf()` を利用して，各画素値の出力がどのようになっているかを確認しながら，結果を出力するとよい．

---

## 5 実験で使用するサーバへのログイン方法について
- **接続サーバ**: `gemini.kodama.com.hiroshima-u.ac.jp`
- **ログイン名**: 自分の学生番号 (`bxxxxxxx`)
- **パスワード**: `!`と学生番号と名前 (姓) の頭文字の英語 1 文字 (小文字) で構成

## 6 サーバへの接続ツールと使用ツール

### Windows OS
- Tera Term と WinSCP をインストールしてください．
- Tera Term (Terminal アプリケーション) で上記接続サーバに ssh で接続しログインしてください．ログイン後は，コマンドライン上で作業する．
- プログラムで生成した画像ファイルを WinSCP を使って，自分の PC にダウンロードしてください．

### Mac OS
- ターミナルから，ssh で上記接続サーバにログインしてください．
- ログイン後は，コマンドライン上で作業する．(Windows と同様)
- ファイルダウンロードには，`sftp serverIPaddress` で接続し，`mget *.jpg` などで一括でダウンロードする．

### 共通
- サーバへ Terminal アプリケーションで接続後，Linux コマンドでディレクトリ移動し，対象となるファイルを修正して，make を実行する．ターミナルウィンドウを 2 つで接続すると作業効率が向上する．
- プログラム作成用のテキストエディタには，emacs か或いは，nano を使用する．

### Emacs / Nano キー操作
`nano` の場合は，` $> nano filename ` でエディタを起動する．
`emacs` の場合は，` $> emacs filename ` でエディタを起動する．

**表 1: Emacs キー操作 1 (代表的なもの)**

| Key 操作 | 動作 |
| `C-x` | Control キーを押しながら x を打つ |
| `C-a` | Control キーを押しながら a を打つ |
| `M-x` | ESC キーを打って離してから x を打つ |
| `M-v` | ESC を打って離してから v を打つ (M は Meta を意味する) |

**表 2: Emacs キー操作 2**

| Key 操作 | 動作 |
| :--- | :--- |
| `C-x C-c` | Emacs 終了 |
| `C-p` | カーソルを上に移動 (previous) |
| `C-n` | カーソルを下に移動 (next) |
| `C-b` | カーソルを左に移動 (back) |
| `C-f` | カーソルを右に移動 (forward) |
| `C-a` | カーソルを行頭に移動 |
| `C-e` | カーソルを行末に移動 |
| `M-v` | 1 ページ前に移動 |
| `C-v` | 1 ページ先に移動 |
| `C-x C-s` | ファイルに現在の内容をセーブ |
| `C-x C-f` | ファイルをオープン |
| `C-x C-w` | ファイルの名前を変更して保存 |
| `BS` | カーソルの左にある文字を削除 |
| `C-d` | カーソル位置にある文字を削除 |
| `C-k` | カーソル位置から行末までを削除 |
| `C-_` / `C-x u` | 元に戻す (Undo) |
| `C-SPC` | 現在のカーソル位置をマーク |
| `C-w` | マークした位置からカーソル位置まで切り取り |
| `M-w` | マークした位置からカーソル位置までコピー |
| `C-y` | 貼り付け |
