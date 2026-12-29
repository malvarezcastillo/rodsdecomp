Fadeout(true, true, 0, 60)
WaitFade()
do
  local local1 = {}
  local local2, local3, local4

  local function GetMidpoint(unit1, unit2) -- lines 1003-1017
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local function PlacePartyNearHero() -- lines 1021-1083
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

  LoadMesData("s0081g.msg")
  DispExtraCharacter(false)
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

  local function ShowPersonMessage(number) -- lines 1137-1149
    local1.NUM = number - 1
    local1.PERSON_MES = local1.NUM + local1.PERSON + local1.SEX * 7
    SetMes(local1.PERSON_MES)
    WaitTime(0.5)
  end

  local1.DEMOCAMERA_Z = 0.25
  local1.BOSSa = LoadUnit(19, 73)
  SetUnitScriptFile(local1.BOSSa, "/script/sub03/sub_0081h.lbn")
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  if GetChrType(1) ~= -1 then
    SetUnitDisp(1, false)
  end
  if GetChrType(2) ~= -1 then
    SetUnitDisp(2, false)
  end
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  SetUnitMotion(local1.PARTNER, 2)
  SetUnitFixMotionFlag(local1.PARTNER, false)
  OnGameFlag(4001)
  OnGameFlag(4004)
  OnGameFlag(4000)
  OnGameFlag(4006)
  OnGameFlag(4007)
  local1.camera = GetCameraDist()
  ChangeCameraDist(130, 1)
  EventCameraMode()
  local1.x, local1.y, local1.z = 0, 0.0078, 0.365
  SetUnitPos(local1.BOSSa, local1.x + 0, local1.y, local1.z + 0)
  SetUnitPos(0, local1.x - 0.8 - 0.15, local1.y, local1.z + 0.8 - 0.15)
  SetUnitPos(local1.PARTNER, local1.x - 0.8 + 0.15, local1.y, local1.z + 0.8 + 0.15)
  SetUnitDir(local1.BOSSa, 0)
  SetUnitDir(0, 2)
  SetUnitDir(local1.PARTNER, 2)
  SetCameraPos(local1.x, local1.y, local1.z - 0.45 - 0.7)
  PlayBgm(27)
  SetFieldBgmNo(27)
  MoveCamera(120, local1.x, local1.y, local1.z - 0.45)
  Fadein(true, false, 60)
  WaitFade()
  WaitMoveCamera()
  WaitTime(1.2)
  local2, local3, local4 = GetMidpoint(0, local1.PARTNER)
  MoveCamera(45, local2, local3, local4 - 0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(0)
  WaitTime(0.5)
  if local1.SEX == 0 then
    SetMes(1)
    WaitTime(0.5)
  else
    SetMes(2)
    WaitTime(0.5)
  end
  local2, local3, local4 = GetUnitPos(local1.BOSSa)
  MoveCamera(30, local2, local3, local4 - 0.45)
  WaitMoveCamera()
  WaitTime(0.1)
  SetUnitMotion(local1.BOSSa, 3)
  SetUnitFixMotionFlag(local1.BOSSa, false)
  WaitTime(0.5)
  Fadeout(true, false, 1, 1)
  WaitFade()
  ShakeCamera(30, 0.5)
  PlaySe(68)
  Fadein(true, false, 10)
  WaitTime(0.5)
  WaitTime(0.5)
  local2, local3, local4 = GetMidpoint(0, local1.PARTNER)
  MoveCamera(15, local2, local3, local4 - 0.25)
  WaitMoveCamera()
  WaitTime(0.1)
  SetMes(3)
  WaitTime(0.5)
  ShowPersonMessage(4)
  WaitTime(0.2)
  SetMes(18)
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
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  CharCameraMode(0)
  UnloadMesData()
  PlacePartyNearHero()
  Fadein(true, true, 60)
  WaitFade()
  OffGameFlag(4000)
end
