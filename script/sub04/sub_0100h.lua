do
  local local1, local2, local3, local4
  local1 = nil
  local2 = nil
  local3 = nil
  local4 = nil
  local local5 = {}
  Fadeout(true, true, 0, 60)
  WaitFade()
  LoadMesData("s0100h.msg")
  PartyIn(0, 0)

  local function GetMidpoint(unit1, unit2) -- lines 1017-1031
    local5.a, local5.b, local5.c = GetUnitPos(unit1)
    local5.aa, local5.bb, local5.cc = GetUnitPos(unit2)
    local5.ra = (local5.a + local5.aa) / 2
    local5.rb = (local5.b + local5.bb) / 2
    local5.rc = (local5.c + local5.cc) / 2
    return local5.ra, local5.rb, local5.rc
  end

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1035-1047
    local5.a, local5.b, local5.c = GetUnitPos(unit1)
    local5.aa, local5.bb, local5.cc = GetUnitPos(unit2)
    local5.a = (local5.a + local5.aa) / 2
    local5.b = (local5.b + local5.bb) / 2
    local5.c = (local5.c + local5.cc) / 2
    MoveCamera(duration, local5.a, local5.b, local5.c + -0.25)
  end

  local function PlacePartyNearHero() -- lines 1051-1113
    Pass()
    local5.PT1 = GetChrType(1)
    local5.PT2 = GetChrType(2)
    local5.x, local5.y, local5.z = GetUnitPos(0)
    local5.dir = GetUnitDir(0)
    if local5.dir == 6 then
      local5.dir = 1
    end
    if local5.dir == 4 then
      local5.dir = 2
    end
    if local5.dir == 7 then
      local5.dir = 0
    end
    if local5.dir == 5 then
      local5.dir = 0
    end
    if local5.PT1 ~= -1 then
      local5.P1t = {
        0.2,
        -0.3,
        -0.2,
        -0.3,
        -0.2,
        0.3,
        0.2,
        0.3
      }
      SetUnitPos(1, local5.x + local5.P1t[local5.dir * 2 + 1], local5.y, local5.z + local5.P1t[local5.dir * 2 + 2])
      SetUnitDir(1, local5.dir)
    end
    if local5.PT2 ~= -1 then
      local5.P2t = {
        0.4,
        -0.15,
        -0.4,
        -0.15,
        -0.4,
        0.15,
        0.4,
        0.15
      }
      SetUnitPos(2, local5.x + local5.P2t[local5.dir * 2 + 1], local5.y, local5.z + local5.P2t[local5.dir * 2 + 2])
      SetUnitDir(2, local5.dir)
    end
  end

  if GetChrType(1) ~= -1 then
    local1, local2, local3 = GetUnitPos(1)
    SetUnitPos(1, local1, local2 - 1, local3)
  end
  if GetChrType(2) ~= -1 then
    local1, local2, local3 = GetUnitPos(2)
    SetUnitPos(2, local1, local2 - 1, local3)
  end
  DispExtraCharacter(false)
  local5.PTR_NUM = 1
  if GetChrType(1) ~= -1 and IsNoClassChange(1) == true then
    local5.PTR_NUM = 1
  else
    local5.PTR_NUM = 2
  end
  local5.CHR_ID = GetChrType(local5.PTR_NUM)
  local5.PARTNER = LoadUnit(local5.CHR_ID, 0)
  local5.UNITNAME = GetUnitName(local5.PTR_NUM)
  SetUnitNameID(local5.PTR_NUM)
  RegistTalkInfoL(local5.UNITNAME, local5.UNITNAME, local5.UNITNAME, local5.PARTNER)
  local5.PERSON = GetPerson(local5.PTR_NUM) + 1
  local5.SEX = GetChrSex(local5.PTR_NUM)

  local function ShowPersonMessage(number) -- lines 1183-1195
    local5.NUM = number - 1
    local5.PERSON_MES = local5.NUM + local5.PERSON + local5.SEX * 7
    SetMes(local5.PERSON_MES)
    WaitTime(0.5)
  end

  local5.ARK = LoadUnit(20, 7)
  local5.BOSSa = LoadUnit(19, 99)
  local5.BOSSb = LoadUnit(19, 99)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("シャーマン ", "Shaman　", "Shaman　", local5.ARK)
  if GetChrType(1) ~= -1 then
    SetUnitDisp(1, false)
  end
  if GetChrType(2) ~= -1 then
    SetUnitDisp(2, false)
  end
  OnGameFlag(4001)
  OnGameFlag(4004)
  OnGameFlag(4000)
  OnGameFlag(4006)
  OnGameFlag(4007)
  local5.camera = GetCameraDist()
  ChangeCameraDist(130, 1)
  EventCameraMode()
  local5.x, local5.y, local5.z = -8.16, 0.0078, -9.08
  SetUnitPos(local5.ARK, local5.x + 0.15, local5.y, local5.z - 0.15)
  SetUnitPos(0, local5.x - 0.3 - 0.1, local5.y, local5.z + 0.3 - 0.1)
  SetUnitPos(local5.PARTNER, local5.x - 0.3 + 0.1, local5.y, local5.z + 0.3 + 0.1)
  SetUnitPos(local5.BOSSa, local5.x - 1.6 - 0.15, local5.y, local5.z + 1.8 - 0.15)
  SetUnitPos(local5.BOSSb, local5.x - 1.6 + 0.15, local5.y, local5.z + 1.8 + 0.15)
  SetUnitAlpha(local5.BOSSa, 0, 0.01)
  SetUnitAlpha(local5.BOSSb, 0, 0.01)
  SetUnitDir(0, 0)
  SetUnitDir(local5.PARTNER, 0)
  SetUnitDir(local5.ARK, 0)
  SetCameraPos(local5.x - 0.6, local5.y, local5.z - 0.25 + 0.6)
  MoveCamera(120, local5.x - 0.4, local5.y, local5.z - 0.25 + 0.4)
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  SetUnitMotion(local5.PARTNER, 2)
  SetUnitFixMotionFlag(local5.PARTNER, false)
  Fadein(true, false, 60)
  WaitFade()
  SetMes(0)
  WaitTime(0.5)
  MoveCamera(30, local5.x - 1.3, local5.y, local5.z + 1.5 - 0.55)
  WaitMoveCamera()
  SetEventMoveSpeedRate(local5.BOSSa, 0.4)
  SetEventMoveSpeedRate(local5.BOSSb, 0.6)
  SetUnitAlpha(local5.BOSSa, 1, 1)
  SetUnitAlpha(local5.BOSSb, 1, 1)
  MoveUnit(local5.BOSSa, 0.2, 0, -0.2, true)
  MoveUnit(local5.BOSSb, 0.2, 0, -0.2, true)
  WaitMoveUnit(local5.BOSSa)
  WaitMoveUnit(local5.BOSSb)
  WaitTime(1)
  MoveCameraBetween(0, local5.PARTNER, 10)
  WaitMoveCamera()
  WaitTime(0.1)
  StartAutoEmotion(0, 0, 1, 96, true)
  StartAutoEmotion(local5.PARTNER, 0, 1)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  StopBgm(60)
  WaitFrame(30)
  Fadeout(true, false, 1, 30)
  WaitFade()
  local5.x, local5.y, local5.z = GetMidpoint(local5.BOSSa, local5.BOSSb)
  MoveCamera(1, local5.x, local5.y, local5.z - 0.25 - 0.3)
  PlaySe(404)
  Fadein(true, false, 30)
  WaitFade()
  WaitTime(0.5)
  PlaySe(403)
  WaitTime(2)
  SetEventMoveSpeedRate(local5.BOSSa, 0.3)
  SetEventMoveSpeedRate(local5.BOSSb, 0.3)
  SetUnitAlpha(local5.BOSSa, 0, 1)
  SetUnitAlpha(local5.BOSSb, 0, 1)
  MoveUnit(local5.BOSSa, -0.7, 0, 0.5, true)
  MoveUnit(local5.BOSSb, -0.5, 0, 0.7, true)
  WaitTime(2)
  MoveCameraBetween(0, local5.PARTNER, 30)
  WaitMoveCamera()
  WaitTime(0.1)
  SetUnitMotion(0, 1)
  SetUnitFixMotionFlag(0, false)
  SetUnitMotion(local5.PARTNER, 1)
  SetUnitFixMotionFlag(local5.PARTNER, false)
  StartAutoEmotion(0, 0, 1, 96, true)
  StartAutoEmotion(local5.PARTNER, 0, 1)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.5)
  PlayBgm(5)
  SetFieldBgmNo(5)
  local5.x, local5.y, local5.z = GetUnitPos(local5.ARK)
  MoveCamera(60, local5.x - 0.25, local5.y, local5.z - 0.25 + 0.25)
  SetMes(5)
  WaitTime(0.5)
  SetUnitDir(0, 2)
  SetUnitDir(local5.PARTNER, 2)
  WaitTime(0.5)
  SetMes(6)
  WaitTime(0.5)
  SetMes(7)
  WaitTime(0.5)
  WaitTime(0.2)
  SetMes(8)
  WaitTime(0.5)
  SetMes(9)
  WaitTime(0.5)
  SetMes(10)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(11)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  ClearTalkInfo()
  UnloadUnit(local5.PARTNER)
  UnloadUnit(local5.ARK)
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
  ChangeCameraDist(local5.camera, 1)
  WaitCameraDist()
  CharCameraMode(0)
  SetUnitMotion(0, 1)
  SetUnitFixMotionFlag(0, false)
  OffGameFlag(4004)
  OffGameFlag(4001)
  OffGameFlag(4000)
  OffGameFlag(4006)
  OffGameFlag(4007)
  OnGameFlag(1863)
  PlacePartyNearHero()
  UnloadMesData()
  UnloadUnit(local5.BOSSa)
  UnloadUnit(local5.BOSSb)
  Fadein(true, true, 60)
  WaitFade()
end
