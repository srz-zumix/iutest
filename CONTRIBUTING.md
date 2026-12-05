# 貢献方法

1. フォークする
1. feature branch を作る
1. 変更するを commit する
1. push
1. プルリクする
1. CI の結果を確認する（重要なのは GitHub Actions です。それ以外は気にしなくて良いです）

fork からのプルリクエストでは、Docker Hub の認証情報が必要なジョブや書き込み権限が必要な一部の処理がスキップされます。
それ以外のテストや lint は引き続き実行されます。
JUnit の結果は、別のチェックではなくジョブの注釈とサマリーに表示されます。

必須の status-check ジョブを持つワークフローでは、トリガーの `paths` / `paths-ignore` を使わないでください。
[共通のパス判定ワークフロー](.github/workflows/path-filter.yml)でテストジョブだけをスキップし、status-check はパス判定ジョブにも依存させます。
これにより、対象外の変更でも必須チェックが報告され、パス判定の失敗も検出できます。手動実行ではパスに関係なくテストを実行します。

----

# How To Contribute

1. Fork it ( https://github.com/srz-zumix/iutest )
1. Create your feature branch (git checkout -b my-new-feature)
1. Commit your changes (git commit -am 'Add some feature')
1. Push to the branch (git push origin my-new-feature)
1. Create new Pull Request
1. Please check the result of CI (Important is GitHub Actions. Other than that, you do not have to worry)

For pull requests from forks, jobs requiring Docker Hub credentials and some operations requiring write permissions are skipped.
Other tests and linters continue to run.
JUnit results appear as job annotations and summaries instead of a separate check.

Do not use trigger-level `paths` / `paths-ignore` in workflows with required status-check jobs.
Use the [shared path-filter workflow](.github/workflows/path-filter.yml) to skip only the test jobs, and include the path-filter job in the status-check dependencies.
This reports required checks even for unrelated changes and detects path-filter failures. Manual runs execute tests regardless of changed paths.

## CUDA の検証 (CUDA testing)

GitHub Actions の [CUDA ワークフロー](.github/workflows/cuda.yml) は、GPU のない
`ubuntu-24.04` (x86-64) ランナー上で CUDA Toolkit 12.6.3 の開発用コンテナーを使います。
コンテナー内のツールチェーンは Ubuntu 22.04.5、`nvcc` 12.6.85、G++ 11.4.0、GNU Make 4.3 です。
`nvcc` には `-ccbin=g++ -std=c++17 -arch=sm_75` を渡します。
`sm_75` は固定のコンパイル対象であり、ランナーの GPU を検出する設定ではありません。

Docker が使える Linux では、リポジトリのルートから同じビルド・ホスト側テストを再現できます。

```sh
docker run --rm --network none --entrypoint bash \
  --user "$(id -u):$(id -g)" --volume "$PWD:/work" --workdir /work \
  nvidia/cuda:12.6.3-devel-ubuntu22.04@sha256:d49bb8a4ff97fb5fe477947a3f02aa8c0a53eae77e11f00ec28618a0bcaa2ad1 \
  -euc '
    make -C projects/cuda -j2 all cuda_kernel_smoke NVCCFLAGS="-ccbin=g++ -std=c++17 -arch=sm_75"
    make -C projects/cuda run RUN_OPTION=--iutest_fail_if_no_test_selected
  '
```

ローカルに CUDA Toolkit、対応するホストコンパイラー、GNU Make がある場合は、
コンテナー内の `make` コマンドを直接実行できます。`nvcc` は `PATH` から検索されます。
別の Toolkit を使うには `CUDA_PATH` にインストール先を指定するか、`NVCC` を指定してください。
ツールチェーンやコンパイルフラグを切り替える前には `make -C projects/cuda clean` を実行してください。

CI では `samples/main.cu` をビルド・リンクしてホスト側テストを実行します。
テストが選択されなかった場合やアサーションが失敗した場合、ジョブも失敗します。
`main.cu` やそこから読み込む `assertion.cpp` の変更で再ビルドされることも確認します。
`cuda_kernel_smoke` は CUDA カーネルを含みますが、CI では**ビルド・リンクのみ**行います。
通常の C++03 を含む非 CUDA ビルドに Toolkit は不要です。CUDA での Google Test 互換モード、
Windows / MSVC（`projects/cuda/make.cmd` を含む）、デバイスコード内の iutest アサーションは検証対象外です。

### 実 GPU での実行

**実 GPU での実行は今回の CI の完了条件には含めず、未検証です。**
[GitHub-hosted GPU larger runner](https://docs.github.com/en/actions/reference/runners/larger-runners#specifications-for-gpu-larger-runners)
には Tesla T4 を搭載する Linux ランナーがありますが、GitHub Team / Enterprise Cloud の
組織または Enterprise 向けで、[公開リポジトリでも課金](https://docs.github.com/en/billing/reference/actions-runner-pricing)
されます。個人アカウント所有の現リポジトリでは採用しません。Self-hosted runner は GPU と
互換ドライバーの用意・保守が必要です。[公開リポジトリでは外部 PR のコードを実行するリスク](https://docs.github.com/en/actions/how-tos/manage-runners/self-hosted-runners/add-runners)
があるため、将来導入する場合は隔離したランナーで、外部 PR ではなくレビュー済みの信頼できる
コミットだけをメンテナーが実行する構成を検討します。

対応する NVIDIA GPU と CUDA Toolkit 互換ドライバーがある Linux ホストでは、上記の方法で
`cuda_kernel_smoke` をビルドし、`./projects/cuda/cuda_kernel_smoke --iutest_fail_if_no_test_selected`
を実行します。必要に応じて `-arch=sm_75` を対象 GPU のアーキテクチャに変更してください。
GPU 上で値を書き込み、起動・同期・コピーなどの CUDA エラーと、ホストに戻した値を
iutest で検証します。GPU やドライバーが利用できなければ失敗します。
結果を共有する際は `nvidia-smi` と `nvcc --version` の出力、および `-arch` の値を記録してください。
