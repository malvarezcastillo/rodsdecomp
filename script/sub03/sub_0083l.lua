SetBgmVolume(0, 120)
Fadeout(true, true, 0, 60)
WaitFade()
DeleteAllEnemy()
do
  local local1 = {}
  local local2, local3, local4

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1003-1009
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.ra, local1.rb, local1.rc + -0.25)
  end

  local function MoveCameraToUnit(unit, duration) -- lines 1011-1015
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    MoveCamera(duration, local1.a, local1.b, local1.c + -0.25)
  end

  local function TurnToUnit(unit, target) -- lines 1016-1046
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

  local function GetMidpoint(unit1, unit2) -- lines 1049-1056
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local function PlacePartyNearHero() -- lines 1062-1124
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

  LoadMesData("s0083l.msg")
  DispExtraCharacter(false)
  OnGameFlag(4004)
  OnGameFlag(4000)
  OnGameFlag(4006)
  OnGameFlag(4007)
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
  RegistTalkInfoL(local1.UNITNAME, local1.UNITNAME, local1.UNITNAME, local1.PARTNER)
  local1.PERSON = GetPerson(local1.PTR_NUM) + 1
  local1.SEX = GetChrSex(local1.PTR_NUM)

  local function ShowPersonMessage(number) -- lines 1185-1191
    local1.NUM = number - 1
    local1.PERSON_MES = local1.NUM + local1.PERSON + local1.SEX * 7
    SetMes(local1.PERSON_MES)
    WaitTime(0.5)
  end

  local1.BOSSa = LoadUnit(19, 48)
  local1.BOSSb = LoadUnit(19, 40)
  local1.BOSSc = LoadUnit(19, 40)
  local1.BOSSd = LoadUnit(19, 40)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL(local1.UNITNAME, local1.UNITNAME, local1.UNITNAME, local1.PARTNER)
  RegistTalkInfoL("首領", "Bandit Boss　", "Bandit Boss　", local1.BOSSa, 110)
  SetUnitPos(0, 4.552, 0.5078, -7.8772)
  local2, local3, local4 = GetUnitPos(0)
  SetUnitPos(local1.PARTNER, local2 + 0.2, local3, local4 + 0.3)
  SetUnitPos(local1.BOSSa, local2 + 1.3, local3, local4 - 0.4)
  SetUnitPos(local1.BOSSb, local2 + 2.2, local3, local4 - 0.4)
  SetUnitPos(local1.BOSSc, local2 + 2.2, local3, local4 - 0.5)
  SetUnitPos(local1.BOSSd, local2 + 2.2, local3, local4 - 0.6)
  SetUnitDir(0, 2)
  SetUnitDir(local1.PARTNER, 2)
  SetUnitDir(local1.BOSSa, 2)
  if GetChrType(1) ~= -1 then
    SetUnitPos(1, -10, 0, 0)
    SetUnitDisp(1, false)
  end
  if GetChrType(2) ~= -1 then
    SetUnitPos(2, -10, 0, 0)
    SetUnitDisp(2, false)
  end
  SetUnitFixMotionFlag(0, false)
  SetUnitFixMotionFlag(local1.PARTNER, false)
  WaitFrame(1)
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  SetUnitMotion(local1.PARTNER, 2)
  SetUnitFixMotionFlag(local1.PARTNER, false)
  SetEventMoveSpeedRate(0, 0.2)
  SetEventMoveSpeedRate(local1.PARTNER, 0.2)
  SetEventMoveSpeedRate(local1.BOSSb, 1.5)
  SetEventMoveSpeedRate(local1.BOSSc, 1.2)
  SetEventMoveSpeedRate(local1.BOSSd, 1.5)
  RegistEnemyAnnihilationScript("/script/sub03/sub_0083m.lbn")
  local1.DEMOCAMERA_Z = 0.3
  local1.camera = GetCameraDist()
  ChangeCameraDist(120)
  EventCameraMode()
  MoveCameraBetween(0, local1.PARTNER, 1)
  WaitTime(0.5)
  PlayBgm(27)
  SetFieldBgmNo(27)
  Fadein(true, false, 60)
  WaitFade()
  ShowPersonMessage(0)
  WaitTime(0.5)
  SetMes(14)
  WaitTime(0.5)
  MoveUnit(0, 0.3, 0, -0.01, true)
  MoveUnit(local1.PARTNER, 0.3, 0, -0.01, true)
  MoveCamera(80, 0.3, 0, 0, true)
  WaitMoveUnit(0)
  SetMes(15)
  WaitTime(0.5)
  SetMes(16)
  WaitTime(0.5)
  SetMes(17)
  WaitTime(0.5)
  MoveCameraToUnit(local1.BOSSa, 30)
  WaitMoveCamera()
  WaitTime(0.7)
  TurnToUnit(local1.BOSSa, 0)
  StartAutoEmotion(local1.BOSSa, 0, 1, 106)
  PlaySe(41)
  WaitTime(1)
  SetMes(18)
  WaitTime(0.5)
  MoveCameraBetween(0, local1.PARTNER, 30)
  ChangeCameraDist(130, 30)
  WaitMoveCamera()
  SetMes(19)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(0)
  MoveUnit(local1.BOSSa, local1.x + 0.4, local1.y, local1.z - 0.15)
  MoveUnit(local1.BOSSb, local1.x + 0.4, local1.y, local1.z + 0.3)
  MoveUnit(local1.BOSSc, local1.x + 0.2, local1.y, local1.z - 0.4)
  MoveUnit(local1.BOSSd, local1.x - 0.2, local1.y, local1.z - 0.3)
  WaitMoveUnit(local1.BOSSa)
  WaitMoveUnit(local1.BOSSd)
  TurnToUnit(local1.BOSSd, 0)
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  SetUnitMotion(local1.PARTNER, 2)
  SetUnitFixMotionFlag(local1.PARTNER, false)
  SetMes(20)
  WaitTime(0.5)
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
  StartAutoEmotion(0, 5, 0.8)
  PlaySe(55)
  WaitTime(0.8)
  SetMes(33)
  WaitTime(0.5)
  SetMes(34)
  WaitTime(0.5)
  SetMes(35)
  WaitTime(0.5)
  ShowPersonMessage(36)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  SetUnitMotion(0, 1)
  SetUnitFixMotionFlag(0, false)
  SetUnitMotion(local1.PARTNER, 1)
  SetUnitFixMotionFlag(local1.PARTNER, false)
  UnloadUnit(local1.PARTNER)
  ClearTalkInfo()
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
  PlacePartyNearHero()
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  UnloadMesData()
  Fadein(true, true, 60)
  WaitFade()
  OffGameFlag(4000)
end
