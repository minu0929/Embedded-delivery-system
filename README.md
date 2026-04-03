# Autonomous Delivery System

ATMega128P와 uC/OS-II 기반의 자율주행 택배 시스템

## 프로젝트 개요
대학교 4학년 임베디드 시스템 수업 팀 프로젝트로 제작한 자율주행 택배 로봇 시스템입니다.

## 주요 기능
- LOADING : 짐 칸 무게 센서로 적재 완료 감지
- DRIVING : 목적지까지 자율 주행 및 장애물 감지/정지
- UNLOADING : 목적지 도착 후 짐 하역 완료 감지

## 사용 기술
- ATMega128P
- C언어
- uC/OS-II (실시간 운영체제)
- 세마포어, 메일박스를 활용한 Task 간 동기화

## 담당 역할
- 시스템 상태(LOADING/DRIVING/UNLOADING) 정의 및 각 상태별 동작 조건 설계
- 각 상태에 따른 Task 코드 작성
- 버튼 입력에 따른 장애물 감지/정지 로직 구현
