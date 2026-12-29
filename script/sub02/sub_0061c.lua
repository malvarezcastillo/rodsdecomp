Fadeout(true, true, 0, 60)
WaitFade()
DeleteAllEnemy()
do
  local local1 = {}

  local function GetMidpoint(unit1, unit2) -- lines 997-1004
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local function PlacePartyNearHero() -- lines 1006-1037
    Pass()
    local1.PT1 = GetChrType(1)
    local1.PT2 = GetChrType(2)
    local1.x, local1.y, local1.z = GetUnitPos(0)
    local1.dir = GetUnitDir(0)
    if local1.dir == 6 then
      local1.dir = 1
    end
    if local1.dir == 4 then
      local1.dir = 2
    end
    if local1.dir == 7 then
      local1.dir = 0
    end
    if local1.dir == 5 then
      local1.dir = 0
    end
    if local1.PT1 ~= -1 then
      local1.P1t = {
        0.2,
        -0.3,
        -0.2,
        -0.3,
        -0.2,
        0.3,
        0.2,
        0.3
      }
      SetUnitPos(1, local1.x + local1.P1t[local1.dir * 2 + 1], local1.y, local1.z + local1.P1t[local1.dir * 2 + 2])
      SetUnitDir(1, local1.dir)
    end
    if local1.PT2 ~= -1 then
      local1.P2t = {
        0.4,
        -0.15,
        -0.4,
        -0.15,
        -0.4,
        0.15,
        0.4,
        0.15
      }
      SetUnitPos(2, local1.x + local1.P2t[local1.dir * 2 + 1], local1.y, local1.z + local1.P2t[local1.dir * 2 + 2])
      SetUnitDir(2, local1.dir)
    end
  end

  local local4, local5, local6
  OnGameFlag(4001)
  OnGameFlag(4004)
  OnGameFlag(4000)
  OnGameFlag(4006)
  OnGameFlag(4007)
  HideParty(1, true)
  HideParty(2, true)
  local1.camera = GetCameraDist()
  ChangeCameraDist(130, 1)
  DispExtraCharacter(false)
  local1.VISERUK = LoadUnit(3, 5)
  local1.LAI = LoadUnit(20, 5)
  local1.NAZO = LoadUnit(20, 88)
  local1.TEKI = LoadUnit(19, 48)
  SetUnitScriptFile(local1.TEKI, "/script/sub02/sub_0061e.lbn")
  SetUnitPos(0, 4.5, 0.5078, -9)
  local4, local5, local6 = GetUnitPos(0)
  SetUnitPos(local1.VISERUK, local4 + 0.2, local5, local6 - 0.2)
  SetUnitPos(local1.LAI, 3.7, 0.5078, -10.2)
  SetUnitPos(local1.NAZO, 3.4, 0.5078, -10)
  SetUnitDir(0, 3)
  SetUnitDir(local1.VISERUK, 3)
  SetUnitDir(local1.NAZO, 2)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ヴィセルク ", "Viselc　", "Viselc　", local1.VISERUK)
  RegistTalkInfoL("ライラック ", "Lilac　", "Lilac　", local1.LAI)
  RegistTalkInfoL("謎の男", "Mysterious Man　", "Mysterious Man　", local1.NAZO)
  EventCameraMode()
  local4, local5, local6 = GetMidpoint(0, local1.VISERUK)
  SetCameraPos(local4, local5, local6 + -0.25)
  LoadMesData("s0061.msg")
  Fadein(true, false, 60)
  WaitFade()
  StartAutoEmotion(local1.VISERUK, 0, 1, 96, true)
  WaitTime(0.5)
  SetMes(19)
  WaitTime(0.5)
  SetMes(20)
  WaitTime(0.5)
  local4, local5, local6 = GetMidpoint(local1.NAZO, local1.LAI)
  MoveCamera(60, local4, local5, local6 + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  SetMes(21)
  WaitTime(0.5)
  SetMes(22)
  WaitTime(0.5)
  SetMes(23)
  WaitTime(0.5)
  SetMes(24)
  WaitTime(0.5)
  SetMes(25)
  WaitTime(0.5)
  StartAutoEmotion(local1.LAI, 7, 1)
  PlaySe(41)
  WaitTime(0.5)
  SetMes(26)
  WaitTime(0.5)
  SetMes(27)
  WaitTime(0.5)
  SetMes(28)
  WaitTime(0.5)
  SetMes(29)
  WaitTime(0.5)
  SetMes(30)
  WaitTime(0.5)
  SetMes(31)
  WaitTime(0.5)
  SetMes(32)
  WaitTime(0.5)
  StartAutoEmotion(local1.NAZO, 25, 1)
  WaitTime(0.5)
  SetBgmVolume(64, 120)
  SetMes(33)
  WaitTime(0.5)
  SetMes(34)
  WaitTime(0.5)
  SetMes(35)
  WaitTime(0.5)
  SetMes(36)
  WaitTime(0.5)
  local4, local5, local6 = GetMidpoint(local1.VISERUK, 0)
  MoveCamera(30, local4, local5, local6 + -0.25)
  WaitMoveCamera()
  WaitTime(0.2)
  SetMes(37)
  WaitTime(0.5)
  SetUnitDir(local1.LAI, 1)
  SetUnitDir(local1.NAZO, 1)
  SetEventMoveSpeedRate(0, 0.5)
  SetEventMoveSpeedRate(local1.VISERUK, 0.5)
  MoveUnit(0, -0.6, 0, -0.6, true)
  MoveUnit(local1.VISERUK, -0.6, 0, -0.6, true)
  MoveCamera(40, -0.8, 0, -0.8, true)
  WaitMoveUnit(0)
  WaitMoveUnit(local1.VISERUK)
  WaitTime(0.5)
  SetMes(38)
  WaitTime(0.5)
  SetMes(39)
  WaitTime(0.5)
  SetMes(40)
  WaitTime(0.5)
  SetMes(41)
  SetBgmVolume(0, 60)
  WaitTime(0.5)
  local4, local5, local6 = GetUnitPos(local1.NAZO)
  MoveCamera(30, local4, local5, local6 - 0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(42)
  WaitTime(0.5)
  WaitMoveCamera()
  PlaySe(77)
  Fadeout(true, false, 1, 20)
  WaitFade()
  local4, local5, local6 = GetUnitPos(local1.NAZO)
  SetUnitPos(local1.TEKI, local4, local5, local6)
  SetUnitPos(local1.NAZO, local4 + 10, local5, local6)
  SetUnitDir(local1.TEKI, 1)
  SetUnitDir(local1.LAI, 0)
  Fadein(true, false, 20)
  WaitFade()
  PlaySe(53)
  WaitTime(0.7)
  local4, local5, local6 = GetUnitPos(local1.LAI)
  MoveCamera(7, local4, local5, local6 - 0.25)
  WaitMoveCamera()
  WaitTime(0.1)
  PlayBgm(22)
  SetFieldBgmNo(22)
  StartAutoEmotion(local1.LAI, 0, 1, 96, true)
  WaitTime(1)
  local4, local5, local6 = GetUnitPos(local1.VISERUK)
  MoveCamera(7, local4 - 0.3, local5, local6 - 0.25)
  WaitMoveCamera()
  WaitTime(0.1)
  SetUnitMotion(0, 2)
  SetUnitMotion(local1.VISERUK, 2)
  SetUnitFixMotionFlag(0, false)
  SetUnitFixMotionFlag(local1.VISERUK, false)
  SetMes(43)
  WaitTime(0.5)
  Fadeout(true, true, 0, 60)
  WaitFade()
  UnloadMesData()
  ClearTalkInfo()
  UnloadUnit(local1.VISERUK)
  UnloadUnit(local1.LAI)
  HideParty(1, false)
  HideParty(2, false)
  PlacePartyNearHero()
  CharCameraMode(0)
  ChangeCameraDist(local1.camera, 1)
  Fadein(true, true, 60)
  WaitFade()
  OffGameFlag(4000)
end
