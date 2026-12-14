# ppmck (F4A fork / F4A フォーク)

This is a fork of [ppmck 9a ex11.3 am1](https://github.com/AoiMoe/ppmck), by
[AoiMoe](https://github.com/AoiMoe) and
[BouKiCHi](https://github.com/BouKiCHi), via [munshkr/ppmck](https://github.com/munshkr/ppmck).
See the original [ppmck website](http://ppmck.web.fc2.com/ppmck.html) for more info.  
これは [ppmck 9a ex11.3 am1](https://github.com/AoiMoe/ppmck)([AoiMoe](https://github.com/AoiMoe) と
[BouKiCHi](https://github.com/BouKiCHi) の作)の、[munshkr/ppmck](https://github.com/munshkr/ppmck) 経由のフォークです。
詳しくは、元の [ppmck のサイト](http://ppmck.web.fc2.com/ppmck.html)を見てください。

Version was renamed to 0.10, to avoid long version names (incompatible on Github).  
バージョンは、GitHub で長いバージョン名が使えないため、0.10 に変えてあります。

## F4A (this fork) / F4A(このフォーク)

### English

This fork adds the **F4A** channel (Famicom 4bit ADPCM, a fictional expansion chip).

- `#EX-F4A` enables F4A. The F4A track is **`c`**.
- `#F4A-PVI file.pvi` names the PVI file (the sample bank). `@F4An = { ... }` defines sample `n`.
- Track commands: `@n` (sample), notes (o5 = the original speed of the sample), `v0-15`, `P0-3` (pan), `q` / `@q` / `k` (gate and key off), `r`, `^`, `&`. Commands such as `D`, `EP`, `EN`, `MP`, `@v`, `@vr` are not available on this track.
- ppmck writes an NSF. To bundle the PVI into an NSFP (NSF + PVI in one file), use `tools/nsfp_pack` from the parent repository.
- Documents (MML syntax, chip spec, the sample tool F4A Studio) are in
  [applesorce/nsfplay_F4A](https://github.com/applesorce/nsfplay_F4A) (`doc/F4A_MML_MANUAL.md`, chapter 4).

### 日本語

このフォークは、**F4A** チャンネル(Famicom 4bit ADPCM、架空の拡張音源)を足したものです。

- `#EX-F4A` で F4A を使うと宣言します。F4A のトラックは **`c`** です。
- `#F4A-PVI ファイル名.pvi` で PVI(サンプルのバンク)を指定し、`@F4An = { ... }` でサンプル `n` を定義します。
- トラックのコマンド: `@n`(サンプルの選択)、音符(o5 = サンプルの元の速さ)、`v0〜15`、`P0〜3`(パン)、`q` / `@q` / `k`(ゲートとキーオフ)、`r`、`^`、`&`。`D`、`EP`、`EN`、`MP`、`@v`、`@vr` などは、このトラックでは使えません。
- ppmck が作るのは NSF です。PVI を同梱した NSFP(NSF と PVI を 1 つにしたファイル)にするには、親のリポジトリの `tools/nsfp_pack` を使います。
- ドキュメント(MML の書き方、チップ仕様、サンプル作成ツールの F4A Studio)は、
  [applesorce/nsfplay_F4A](https://github.com/applesorce/nsfplay_F4A) にあります(`doc/F4A_MML_MANUAL.md` の第 4 章)。

## Differences from upstream / 元との違い

* Source code files were converted from Shift-JIS and EUC-JP to UTF-8 / ソースコードを、Shift-JIS と EUC-JP から UTF-8 に変換した
* Default Makefile is for Unix on ppmck / ppmck の既定の Makefile は、Unix 用
* Simplified compile script for Unix / Unix 用のコンパイルスクリプトを簡単にした
* F4A channel (above) / F4A チャンネル(上の説明)
* CI builds for Linux and Windows / CI で、Linux 用と Windows 用をビルドする

## Usage / 使い方

Use `mknsf` to simply generate a .nsf from an .mml file / `mknsf` で、.mml から .nsf を作ります:

```
$ mknsf my_song.mml
```

## Install / インストール

Download the build for your OS from [Releases](https://github.com/applesorce/ppmck_F4A/releases).  
お使いの OS 用のファイルを、[Releases](https://github.com/applesorce/ppmck_F4A/releases) からダウンロードしてください。

* `ppmck-0.10-linux-amd64.zip` (Linux)
* `ppmck-windows-x64.zip` (Windows)

### Linux / OSX

* Extract the .zip file on some directory, like `~/ppmck`. / .zip を、`~/ppmck` などのディレクトリに展開します。
* Edit the `~/.bashrc` and add the following lines at the end of the file / `~/.bashrc` の最後に、次の行を足します:

```bash
# PPMCK setup
export PPMCK_BASEDIR=$HOME/ppmck
export PATH=$PATH:$PPMCK_BASEDIR/bin
```

* Re-open your terminal or run `source .bashrc` to have changes applied. / 端末を開き直すか、`source .bashrc` を実行します。

### Windows

* Extract `ppmck-windows-x64.zip`. It contains `bin/ppmckc.exe`, `bin/nesasm.exe`, `bin/pceas.exe`, `nes_include/` and the DLLs they need. / `ppmck-windows-x64.zip` を展開します。中身は、`bin/ppmckc.exe`、`bin/nesasm.exe`、`bin/pceas.exe`、`nes_include/`、それらが使う DLL です。
* `mknsf` is a shell script and is not included. Run `ppmckc` and `nesasm` yourself (see the parent repository's `doc/F4A_MML_MANUAL.md`, section 4.1). / `mknsf` はシェルスクリプトなので、入っていません。`ppmckc` と `nesasm` を、自分で順に実行します(親のリポジトリの `doc/F4A_MML_MANUAL.md` の 4.1 節)。
* The Windows build is made by CI. It has not been checked by hand on Windows. / Windows 版は、CI で作っています。Windows で手を動かした確認は、していません。

### Source code / ソースコード

* Download the source code either from Github or by cloning the repository. / ソースコードを、GitHub からダウンロードするか、リポジトリを clone します。
* Run `make` to compile both ppmck compiler (`ppmckc`) and Nesasm assembler (`nesasm`). / `make` で、ppmck のコンパイラ(`ppmckc`)と、Nesasm のアセンブラ(`nesasm`)の両方をビルドします。
* Follow the instructions for configuring your `$PATH` to your `bin/` directory inside the repository. / 上の手順に従って、リポジトリの中の `bin/` を `$PATH` に通します。
