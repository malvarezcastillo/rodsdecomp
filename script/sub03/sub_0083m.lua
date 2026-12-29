SetBgmVolume(0, 120)
Fadeout(true, true, 0, 60)
WaitFade()
do
  local local1 = {}
  local local2, local3, local4

  local function GetMidpoint(unit1, unit2) -- lines 1003-1010
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local function PlacePartyNearHero() -- lines 1014-1074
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

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1075-1081
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.ra, local1.rb, local1.rc + -0.25)
  end

  local function MoveCameraToUnit(unit, duration) -- lines 1083-1087
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    MoveCamera(duration, local1.a, local1.b, local1.c + -0.25)
  end

  local function TurnToUnit(unit, target) -- lines 1088-1118
    local1.x1, local1.y1, local1.z1 = GetUnitPos(unit)
    local1.x2, local1.y2, local1.z2 = GetUnitPos(target)
    if local1.z1 <= local1.z2 then
      if local1.x1 <= local1.x2 then
        SetUnitDir(unit, 1)
      else
        SetUnitDir(unit, 0)
      end
    elseif local1.x1 <= local1.x2 then
      SetUnitDir(unit, 2)
    else
      SetUnitDir(unit, 3)
    end
  end

  LoadMesData("s0083m.msg")
  DispExtraCharacter(false)
  OnGameFlag(4000)
  local1.PTR_NUM = 1
  if GetChrType(1) ~= -1 and IsNoClassChange(1) == true then
    local1.PTR_NUM = 1
  else
    local1.PTR_NUM = 2
  end
  local1.CHR_ID = GetChrType(local1.PTR_NUM)
  local1.PARTNER = LoadUnit(local1.CHR_ID, 0)
  local1.UNITNAME = GetUnitName(local1.PTR_NUM)
  SetUnitNameID(local1.PTR_NUM)
  local1.PERSON = GetPerson(local1.PTR_NUM) + 1
  local1.SEX = GetChrSex(local1.PTR_NUM)

  local function ShowPersonMessage(number) -- lines 1162-1168
    local1.NUM = number - 1
    local1.PERSON_MES = local1.NUM + local1.PERSON + local1.SEX * 7
    SetMes(local1.PERSON_MES)
    WaitTime(0.5)
  end

  local1.BOSSa = LoadUnit(19, 48)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL(local1.UNITNAME, local1.UNITNAME, local1.UNITNAME, local1.PARTNER)
  RegistTalkInfoL("首領", "Bandit Boss　", "Bandit Boss　", local1.BOSSa, 110)
  SetUnitPos(0, 4.7426, 0.5078, -8.1921)
  local2, local3, local4 = GetUnitPos(0)
  SetUnitPos(local1.PARTNER, local2 + 0.4, local3, local4)
  SetUnitPos(local1.BOSSa, local2 + 0.2, local3, local4 + 0.4)
  SetUnitDir(0, 1)
  SetUnitDir(local1.BOSSa, 2)
  SetUnitFixMotionFlag(0, false)
  SetUnitFixMotionFlag(local1.PARTNER, false)
  WaitFrame(1)
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  SetUnitMotion(local1.PARTNER, 2)
  SetUnitFixMotionFlag(local1.PARTNER, false)
  local2, local3, local4 = GetUnitPos(0)
  SetEventMoveSpeedRate(local1.BOSSa, 2)
  if GetChrType(1) ~= -1 then
    SetUnitPos(1, -10, 0, 0)
    SetUnitDisp(1, false)
  end
  if GetChrType(2) ~= -1 then
    SetUnitPos(2, -10, 0, 0)
    SetUnitDisp(2, false)
  end
  local1.camera = GetCameraDist()
  ChangeCameraDist(120)
  EventCameraMode()
  local2, local3, local4 = GetMidpoint(0, local1.PARTNER)
  SetCameraPos(local2, local3, local4 - 0.2)
  WaitTime(0.5)
  OnGameFlag(4001)
  OnGameFlag(4000)
  PlayBgm(5)
  SetFieldBgmNo(5)
  Fadein(true, false, 60)
  WaitFade()
  StartEmotion(local1.BOSSa, 15, 106)
  SetMes(0)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  EndEmotion(local1.BOSSa)
  SetMes(3)
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  SetMes(6)
  WaitTime(0.5)
  ShowPersonMessage(7)
  SetMes(21)
  WaitTime(0.5)
  SetMes(22)
  WaitTime(0.5)
  ShowPersonMessage(23)
  WaitTime(0.5)
  SetUnitMotion(0, 1)
  SetUnitFixMotionFlag(0, false)
  SetUnitMotion(local1.PARTNER, 1)
  SetUnitFixMotionFlag(local1.PARTNER, false)
  WaitTime(0.5)
  SetMes(37)
  WaitTime(0.5)
  SetMes(38)
  WaitTime(0.5)
  SetMes(39)
  WaitTime(0.5)
  SetUnitMotion(local1.BOSSa, 3)
  SetUnitFixMotionFlag(local1.BOSSa, false)
  PlaySe(66)
  SetMes(40)
  WaitTime(0.5)
  SetMes(41)
  WaitTime(0.5)
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  SetUnitMotion(local1.PARTNER, 2)
  SetUnitFixMotionFlag(local1.PARTNER, false)
  SetMes(42)
  WaitTime(0.5)
  SetMes(43)
  WaitTime(0.5)
  StartAutoEmotion(0, 0, 1)
  StartAutoEmotion(local1.PARTNER, 0, 1)
  SetUnitMotion(local1.BOSSa, 3)
  SetUnitFixMotionFlag(local1.BOSSa, false)
  local1.x, local1.y, local1.z = GetUnitPos(local1.BOSSa)
  CreateEffect(local1.x + 0.07, local1.y + 0.25, local1.z + 0.1, 2, 236)
  PlaySe(115)
  WaitFrame(20)
  Fadeout(true, false, 1, 30)
  WaitFade()
  WaitFrame(30)
  local1.ex, local1.ey, local1.ez = GetUnitPos(0)
  local1.ef = CreateEffect(local1.ex, local1.ey + 0.1, local1.ez, 2, 30, true)
  local1.ex, local1.ey, local1.ez = GetUnitPos(local1.PARTNER)
  local1.ef2 = CreateEffect(local1.ex, local1.ey + 0.1, local1.ez, 2, 30, true)
  local1.x, local1.y, local1.z = GetUnitPos(local1.BOSSa)
  SetUnitPos(local1.BOSSa, local1.x - 1.5, local1.y, local1.z, true)
  SetUnitDir(local1.BOSSa, 2)
  Fadein(true, false, 30)
  WaitFade()
  SetMes(45)
  WaitTime(0.5)
  ShowPersonMessage(46)
  WaitTime(0.5)
  MoveCameraToUnit(local1.BOSSa, 30)
  WaitMoveCamera()
  SetMes(60)
  WaitTime(0.5)
  TurnToUnit(0, local1.BOSSa)
  SetMes(61)
  WaitTime(0.5)
  SetMes(62)
  WaitTime(0.5)
  SetMes(63)
  WaitTime(0.5)
  SetMes(64)
  WaitTime(0.5)
  SetMes(65)
  WaitTime(0.5)
  SetMes(66)
  WaitTime(0.5)
  SetMes(67)
  WaitTime(0.5)
  SetMes(68)
  WaitTime(0.5)
  SetMes(69)
  WaitTime(0.5)
  MoveUnit(local1.BOSSa, -2, 0, 0, true)
  WaitMoveUnit(local1.BOSSa)
  MoveCameraBetween(0, local1.PARTNER, 60)
  WaitMoveCamera()
  WaitTime(1)
  SetMes(70)
  WaitTime(0.5)
  WaitTime(0.5)
  DeleteEffect(local1.ef)
  DeleteEffect(local1.ef2)
  WaitTime(0.5)
  ShowPersonMessage(71)
  TurnToUnit(0, local1.PARTNER)
  SetMes(85)
  WaitTime(0.5)
  SetMes(86)
  WaitTime(0.5)
  SetMes(87)
  WaitTime(0.5)
  SetMes(88)
  WaitTime(0.5)
  SetMes(89)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  ClearTalkInfo()
  UnloadUnit(local1.PARTNER)
  UnloadUnit(local1.BOSSa)
  DispExtraCharacter(true)
  if GetChrType(1) ~= -1 then
    SetUnitDisp(1, true)
  end
  if GetChrType(2) ~= -1 then
    SetUnitDisp(2, true)
  end
  HideParty(1, true)
  HideParty(2, true)
  HideParty(1, false)
  HideParty(2, false)
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  SetUnitMotion(0, 1)
  SetUnitFixMotionFlag(0, false)
  OffGameFlag(4004)
  OffGameFlag(4001)
  OffGameFlag(4000)
  OffGameFlag(4006)
  OffGameFlag(4007)
  OnGameFlag(1748)
  UnloadMesData()
  PlacePartyNearHero()
  Fadein(true, true, 60)
  WaitFade()
end
