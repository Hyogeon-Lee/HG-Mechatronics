# 01_Software Functions

연구·개발에 재사용 가능한 **코드, 함수, 스크립트**를 기능별로 모읍니다.

## 등록된 기능

| 기능 | 용도 | 언어 |
|---|---|---|
| [`coilTurn`](coilTurn) | 사각 단면(dx×dy)과 AWG 규격으로 최대 권선수·점적률 추정 | MATLAB, C++, Python |

## 폴더 구조

기능 이름 폴더를 만들고, 그 안을 언어별 폴더로 나눕니다.

```
<기능 이름>/
├── README.md      기능 설명, 사용법, 그림
├── images/        README에 넣는 그림
├── MATLAB/
├── C++/
├── Python/
└── LabVIEW/
```

필요한 언어 폴더만 만듭니다.

## 올리는 법

- 기능 폴더에 `README.md`를 두고 용도, 입력·출력, 사용법을 적습니다. 결과 그림이 있으면 `images/`에 넣고 함께 첨부합니다.
- 각 코드 파일 맨 위에 5줄 헤더 주석을 붙입니다. 양식은 [`../_templates/HEADER.md`](../_templates/HEADER.md) 참고.
- 파일명은 함수명과 일치시키고 공백 없이 씁니다 (예: `bandpass_filter.m`).
- LabVIEW VI는 파일 안에 주석을 넣기 어려우므로 **VI Properties → Documentation → VI Description** 칸에 5줄 헤더를 적거나, 같은 이름의 `<VI이름>.md` 파일을 함께 둡니다. 의존성 칸에 LabVIEW 버전을 적습니다 (예: `LabVIEW 2023 Q3`).
