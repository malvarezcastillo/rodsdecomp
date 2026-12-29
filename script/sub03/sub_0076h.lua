Fadeout(true, true, 0, 60)
WaitFade()
do
  local local1 = {}
  local local2, local3, local4

  local function MoveCameraToUnit(unit, duration) -- lines 1003-1007
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    MoveCamera(duration, local1.a, local1.b, local1.c + -0.25)
  end

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1011-1023
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.a = (local1.a + local1.aa) / 2
    local1.b = (local1.b + local1.bb) / 2
    local1.c = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.a, local1.b, local1.c + -0.25)
  end

  local function PlacePartyNearHero() -- lines 1029-1091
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

  StopBgm(60)
  PlayBgm(5)
  SetFieldBgmNo(5)
  LoadMesData("s0076h.msg")
  DispExtraCharacter(false)
  local1.BOSSa = LoadUnit(19, 97)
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

  local function ShowPersonMessage(number) -- lines 1165-1177
    local1.NUM = number - 1
    local1.PERSON_MES = local1.NUM + local1.PERSON + local1.SEX * 7
    SetMes(local1.PERSON_MES)
    WaitTime(0.5)
  end

  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  if GetChrType(1) ~= -1 then
    SetUnitDisp(1, false)
  end
  if GetChrType(2) ~= -1 then
    SetUnitDisp(2, false)
  end
  local1.camera = GetCameraDist()
  ChangeCameraDist(130, 1)
  EventCameraMode()
  OnGameFlag(4001)
  OnGameFlag(4000)
  local1.x, local1.y, local1.z = -0.97, 1.5078, -1.624
  SetUnitPos(local1.BOSSa, local1.x, local1.y, local1.z)
  SetUnitPos(0, local1.x + 0.3 - 0.1, local1.y, local1.z + 0.3 + 0.1)
  SetUnitPos(local1.PARTNER, local1.x + 0.3 + 0.1, local1.y, local1.z + 0.3 - 0.1)
  SetUnitDir(local1.BOSSa, 1)
  SetUnitDir(0, 3)
  SetUnitDir(local1.PARTNER, 3)
  SetCameraPos(local1.x + 0.2, local1.y, local1.z - 0.25 + 0.2)
  SetUnitMotion(local1.BOSSa, 3)
  WaitUnitMotion(local1.BOSSa)
  StartEmotion(local1.BOSSa, 15, 120, false, 10)
  Fadein(true, false, 60)
  WaitFade()
  WaitTime(0.5)
  SetMes(0)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  SetMes(6)
  WaitTime(0.5)
  StartEmotion(0, 10)
  WaitTime(1.5)
  EndEmotion(0)
  WaitTime(0.5)
  SetMes(7)
  WaitTime(0.5)
  WaitTime(0.5)
  MoveCameraBetween(0, local1.PARTNER, 30)
  WaitMoveCamera()
  WaitTime(0.7)
  SetUnitDir(0, 2)
  SetUnitDir(local1.PARTNER, 0)
  WaitTime(0.5)
  SetMes(8)
  WaitTime(0.5)
  ShowPersonMessage(9)
  SetMes(23)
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
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  CharCameraMode(0)
  SetUnitMotion(0, 1)
  SetUnitFixMotionFlag(0, false)
  OffGameFlag(4004)
  OffGameFlag(4001)
  OffGameFlag(4000)
  OffGameFlag(4006)
  OffGameFlag(4007)
  OnGameFlag(1584)
  UnloadMesData()
  PlacePartyNearHero()
  Fadein(true, true, 60)
  WaitFade()
end
