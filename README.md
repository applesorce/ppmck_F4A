# ppmck (F4A fork)

[English](#english) | [日本語](#日本語)

---

# English

This is a fork of [ppmck 9a ex11.3 am1](https://github.com/AoiMoe/ppmck), by
[AoiMoe](https://github.com/AoiMoe) and
[BouKiCHi](https://github.com/BouKiCHi), via [munshkr/ppmck](https://github.com/munshkr/ppmck).
See the original [ppmck website](http://ppmck.web.fc2.com/ppmck.html) for more info.

Version was renamed to 0.10, to avoid long version names (incompatible on Github).

## F4A (this fork)

This fork adds the **F4A** channel (Famicom 4bit ADPCM, a fictional expansion chip).

- `#EX-F4A` enables F4A. The F4A track is **`c`**.
- `#F4A-PVI file.pvi` names the PVI file (the sample bank). `@F4An = { ... }` defines sample `n`.
- Track commands: `@n` (sample), notes (o5 = the original speed of the sample), `v0-15`, `P0-3` (pan), `q` / `@q` / `k` (gate and key off), `r`, `^`, `&`. Commands such as `D`, `EP`, `EN`, `MP`, `@v`, `@vr` are not available on this track.
- **PVI size**: the compiler does not check the size of the PVI. The emulator (nsfplay) accepts a data part up to 2 MB, but the real hardware loads up to **0x1FFF00 bytes** (65,528 units, last end address 0xFFF7) and refuses a larger PVI (`F4A data too big`). Keep the PVI at that size or less for the real hardware.
- ppmck writes an NSF. To bundle the PVI into an NSFP (NSF + PVI in one file), use `tools/nsfp_pack` from the parent repository.
- Documents (MML syntax, chip spec, the sample tool F4A Studio) are in
  [applesorce/nsfplay_F4A](https://github.com/applesorce/nsfplay_F4A) (`doc/F4A_MML_MANUAL.md`, chapter 4).

## Differences from upstream

* Source code files were converted from Shift-JIS and EUC-JP to UTF-8
* Default Makefile is for Unix on ppmck
* Simplified compile script for Unix
* F4A channel (above)
* CI builds for Linux and Windows

## Usage

Use `mknsf` to simply generate a .nsf from an .mml file:

```
$ mknsf my_song.mml
```

## Install

Download the build for your OS from [Releases](https://github.com/applesorce/ppmck_F4A/releases).

* `ppmck-0.10-linux-amd64.zip` (Linux)
* `ppmck-windows-x64.zip` (Windows)

### Linux / OSX

* Extract the .zip file on some directory, like `~/ppmck`.
* Edit the `~/.bashrc` and add the following lines at the end of the file:

```bash
# PPMCK setup
export PPMCK_BASEDIR=$HOME/ppmck
export PATH=$PATH:$PPMCK_BASEDIR/bin
```

* Re-open your terminal or run `source .bashrc` to have changes applied.

### Windows

* Extract `ppmck-windows-x64.zip`. It contains `bin/ppmckc.exe`, `bin/nesasm.exe`, `bin/pceas.exe`, `nes_include/` and the DLLs they need.
* `mknsf` is a shell script and is not included. Run `ppmckc` and `nesasm` yourself (see the parent repository's `doc/F4A_MML_MANUAL.md`, section 4.1).
* The Windows build is made by CI. It has not been checked by hand on Windows.

### Source code

* Download the source code either from Github or by cloning the repository.
* Run `make` to compile both ppmck compiler (`ppmckc`) and Nesasm assembler (`nesasm`).
* Follow the instructions for configuring your `$PATH` to your `bin/` directory inside the repository.

---

# 日本語

これは [ppmck 9a ex11.3 am1](https://github.com/AoiMoe/ppmck)([AoiMoe](https://github.com/AoiMoe) と
[BouKiCHi](https://github.com/BouKiCHi) の作)の、[munshkr/ppmck](https://github.com/munshkr/ppmck) 経由のフォークです。
詳しくは、元の [ppmck のサイト](http://ppmck.web.fc2.com/ppmck.html)を見てください。

バージョンは、GitHub で長いバージョン名が使えないため、0.10 に変えてあります。

## F4A(このフォーク)

このフォークは、**F4A** チャンネル(Famicom 4bit ADPCM、架空の拡張音源)を足したものです。

- `#EX-F4A` で F4A を使うと宣言します。F4A のトラックは **`c`** です。
- `#F4A-PVI ファイル名.pvi` で PVI(サンプルのバンク)を指定し、`@F4An = { ... }` でサンプル `n` を定義します。
- トラックのコマンド: `@n`(サンプルの選択)、音符(o5 = サンプルの元の速さ)、`v0〜15`、`P0〜3`(パン)、`q` / `@q` / `k`(ゲートとキーオフ)、`r`、`^`、`&`。`D`、`EP`、`EN`、`MP`、`@v`、`@vr` などは、このトラックでは使えません。
- **PVI の大きさ**: コンパイラは、PVI の大きさを検査しません。エミュレータ(nsfplay)は、データ部が 2 MB まで受け付けますが、実機が読み込めるのは **0x1FFF00 バイト**(65,528 ユニット、最後の終了アドレスは 0xFFF7)までで、超える PVI は断られます(`F4A data too big`)。実機で鳴らすなら、この大きさ以下にしてください。
- ppmck が作るのは NSF です。PVI を同梱した NSFP(NSF と PVI を 1 つにしたファイル)にするには、親のリポジトリの `tools/nsfp_pack` を使います。
- ドキュメント(MML の書き方、チップ仕様、サンプル作成ツールの F4A Studio)は、
  [applesorce/nsfplay_F4A](https://github.com/applesorce/nsfplay_F4A) にあります(`doc/F4A_MML_MANUAL.md` の第 4 章)。

## 元との違い

* ソースコードを、Shift-JIS と EUC-JP から UTF-8 に変換した
* ppmck の既定の Makefile は、Unix 用
* Unix 用のコンパイルスクリプトを簡単にした
* F4A チャンネル(上の説明)
* CI で、Linux 用と Windows 用をビルドする

## 使い方

`mknsf` で、.mml から .nsf を作ります。

```
$ mknsf my_song.mml
```

## インストール

お使いの OS 用のファイルを、[Releases](https://github.com/applesorce/ppmck_F4A/releases) からダウンロードしてください。

* `ppmck-0.10-linux-amd64.zip`(Linux)
* `ppmck-windows-x64.zip`(Windows)

### Linux / OSX

* .zip を、`~/ppmck` などのディレクトリに展開します。
* `~/.bashrc` の最後に、次の行を足します。

```bash
# PPMCK setup
export PPMCK_BASEDIR=$HOME/ppmck
export PATH=$PATH:$PPMCK_BASEDIR/bin
```

* 端末を開き直すか、`source .bashrc` を実行します。

### Windows

* `ppmck-windows-x64.zip` を展開します。中身は、`bin/ppmckc.exe`、`bin/nesasm.exe`、`bin/pceas.exe`、`nes_include/`、それらが使う DLL です。
* `mknsf` はシェルスクリプトなので、入っていません。`ppmckc` と `nesasm` を、自分で順に実行します(親のリポジトリの `doc/F4A_MML_MANUAL.md` の 4.1 節)。
* Windows 版は、CI で作っています。Windows で手を動かした確認は、していません。

### ソースコード

* ソースコードを、GitHub からダウンロードするか、リポジトリを clone します。
* `make` で、ppmck のコンパイラ(`ppmckc`)と、Nesasm のアセンブラ(`nesasm`)の両方をビルドします。
* 上の手順に従って、リポジトリの中の `bin/` を `$PATH` に通します。
