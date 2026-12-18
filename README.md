# RIP-LAB 통계 분석 튜토리얼

가상의 저배경 검출기 **RIP-Detector** 의 모의 데이터로 실제 실험과 같은 순서의 통계 분석을 직접 해 보는 튜토리얼입니다.
데이터 품질 점검부터 사건 선택, 배경 모델링, 신호의 상한과 발견, 감도 예측까지 다룹니다.

| 단계 | 내용 | 안내서 |
|:---|:---|:---|
| **Part 0** 기초 | Python, 확률분포, 오차, χ² 와 likelihood, 수치 피트 (Colab 노트북 5 개) | `docs/guide_part0` |
| **Part A** Run1 | 6개월 데이터: 데이터 품질 → 사건 선택 → 배경 모델 → 신호의 상한 → 감도 | `docs/guide_partA` |
| **Part B** Run2 | 3년 데이터: 시간 분석 → 결합 피트 → 신호 관측 → 예측과 비교 | `docs/guide_partB` |
| 참고서 | 용어집과 개념 정리. 모르는 용어가 나오면 여기서 찾습니다 | `docs/reference` |

**처음이라면** 안내문 [`docs/welcome.md`](docs/welcome.md) 부터 읽으세요.

> **물리학 특론 · 통계 수업을 듣는 학생**은 [`stat_course/`](stat_course/) 의 안내를 보세요. 주차별 실습 노트북을 Colab 링크로 바로 열 수 있습니다.

안내서와 참고서는 md 와 pdf 두 가지로 있습니다. GitHub 에서는 md 를 바로 읽을 수 있습니다.

---

## 시작하기

### olaf 계정을 기다리는 동안: Part 0 을 Colab 으로

설치할 것이 없습니다. 구글 계정만 있으면 됩니다. 아래 링크를 누르면 노트북이 Colab 에서 열립니다.
작업한 노트북은 `파일 → Drive에 사본 저장` 으로 자기 Drive 에 저장하세요.

| 노트북 | 내용 |
|:---|:---|
| [P0-1](https://colab.research.google.com/github/RIP-LAB-JEJUNU/rip-stat-tutorial/blob/main/part0/P0-1_python_basics.ipynb) | Python, numpy, matplotlib 기초 |
| [P0-2](https://colab.research.google.com/github/RIP-LAB-JEJUNU/rip-stat-tutorial/blob/main/part0/P0-2_distributions.ipynb) | 확률분포 |
| [P0-3](https://colab.research.google.com/github/RIP-LAB-JEJUNU/rip-stat-tutorial/blob/main/part0/P0-3_errors.ipynb) | 측정과 오차 |
| [P0-4](https://colab.research.google.com/github/RIP-LAB-JEJUNU/rip-stat-tutorial/blob/main/part0/P0-4_chi2_likelihood.ipynb) | χ² 와 likelihood |
| [P0-5](https://colab.research.google.com/github/RIP-LAB-JEJUNU/rip-stat-tutorial/blob/main/part0/P0-5_numerical_fit.ipynb) | 수치 피트 (iminuit) |

### olaf 에서: 처음 한 번만

olaf 에 접속해서 아래를 그대로 붙여 넣습니다.

```bash
# 1) 튜토리얼용 Python 환경을 'rip' 이라는 명령으로 켤 수 있게 등록
echo "alias rip='. /proj/internal_group/cup/yjko/edu_env/setup_rip.sh'" >> ~/.bashrc
source ~/.bashrc

# 2) 튜토리얼 내려받기 (홈 폴더에 rip-stat-tutorial 폴더가 생김)
cd ~
git clone https://github.com/RIP-LAB-JEJUNU/rip-stat-tutorial.git
```

- Python 환경은 연구실 공용으로 이미 설치되어 있어 각자 설치할 필요가 없습니다. `rip` 은 그 환경을 켜기만 합니다. 공용 환경은 읽기 전용이라 `pip install` 로 패키지를 추가할 수 없습니다.
- 다른 패키지가 필요하면 교수님께 말씀드리세요.

### olaf 에서: 작업할 때마다

```bash
rip                        # Python 환경 켜기. "rip-stat-tutorial env: Python 3.11..." 이 나오면 성공
cd ~/rip-stat-tutorial
git pull                   # 튜토리얼이 고쳐졌으면 받아 오기 (my_work/ 는 건드리지 않음)
```

- 스크립트는 `python 파일이름.py` 로 실행합니다. 노트북을 쓰고 싶으면 `jupyter lab --no-browser --port=8888` 로 켜고, 자기 컴퓨터에서 `ssh -L 8888:localhost:8888 아이디@olaf주소` 로 접속한 뒤 브라우저에서 엽니다. 막히면 선배에게 물어보세요.
- COSINE 작업 등으로 `kims` 도 쓴다면 **`kims` 를 먼저, `rip` 을 나중에** 칩니다(`kims` 가 PATH 를 새로 정하기 때문).

### 개인 컴퓨터에서 (선택)

conda(또는 mamba)가 있으면 같은 환경을 만들 수 있습니다.

```bash
git clone https://github.com/RIP-LAB-JEJUNU/rip-stat-tutorial.git
cd rip-stat-tutorial
conda env create -f environment.yml
conda activate rip-tutorial
```

---

## 진행 방식

1. **Part 0 → Part A → Part B** 순서로 합니다. Part 0 의 내용을 이미 안다면 발표로 확인하고 넘어갈 수 있습니다.
2. 각 단계(예: A1)에서 안내서의 **목표**와 **배경 지식**을 읽고 **할 일**을 합니다.
3. 단계를 마치면 **결과물**, **생각해 볼 것**의 답, **핵심 용어**를 정리해 **발표**합니다. 설명이 부족하면 그 단계를 다시 하고 다시 발표합니다.
4. 기간은 정해져 있지 않습니다. 자기 속도로 하되, 1년 안에 마치는 것을 목표로 합니다.

**규칙**

- 자기 코드, 결과, 발표 자료는 `my_work/` 에 둡니다. 레포의 다른 파일은 고치지 마세요(`git pull` 이 꼬입니다).
- **AI 를 써도 됩니다.** 다만 발표에서 코드 한 줄 한 줄과 결과를 **자기 말로 설명할 수 있어야** 합니다.
- 모르는 용어가 나오면 참고서(`docs/reference`)의 용어집에서 찾아 공부하고, 다음 발표에서 설명합니다.
- 막히면 먼저 튜토리얼을 해 본 선배에게 물어보세요.
- Part A 를 하는 동안에는 `data/release2/` (Run2 데이터)를 쓰지 않습니다. Part B 에서 엽니다.

---

## 폴더 구성

| 폴더 | 내용 |
|:---|:---|
| `docs/` | 안내서(Part 0, A, B)와 참고서 (md, pdf) |
| `part0/` | Part 0 노트북 (Colab 에서도 열림) |
| `data/release1/` | Run1 데이터와 시뮬레이션 템플릿 (Part 0, A) |
| `data/release2/` | Run2 데이터 (Part B) |
| `tools/csv2root.C` | CSV 를 ROOT 파일로 바꾸는 매크로 (ROOT 를 쓰고 싶을 때) |
| `stat_course/` | 물리학 특론 · 통계 수업 실습 노트북과 슬라이드 (Colab 에서 열림) |
| `my_work/` | 자기 작업 폴더 (git 이 무시함) |
| `environment.yml` | 개인 컴퓨터에서 같은 Python 환경을 만들 때 |
