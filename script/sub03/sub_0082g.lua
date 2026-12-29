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

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1021-1033
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.ra, local1.rb, local1.rc - 0.1 + -0.25)
  end

  local function PlacePartyNearHero() -- lines 1037-1099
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

  if GetChrType(1) ~= -1 then
    local2, local3, local4 = GetUnitPos(1)
    SetUnitPos(1, local2, local3 + 1, local4)
  end
  if GetChrType(2) ~= -1 then
    local2, local3, local4 = GetUnitPos(2)
    SetUnitPos(2, local2, local3 + 1, local4)
  end
  LoadMesData("s0082g.msg")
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

  local function ShowPersonMessage(number) -- lines 1173-1185
    local1.NUM = number - 1
    local1.PERSON_MES = local1.NUM + local1.PERSON + local1.SEX * 7
    SetMes(local1.PERSON_MES)
    WaitTime(0.5)
  end

  local1.BOSS = LoadUnit(19, 115)
  SetUnitPos(local1.BOSS, 2.06543, 0.007812, -4.586426)
  SetUnitScriptFile(local1.BOSS, "/script/sub03/sub_0082h.lbn")
  SetUnitDir(local1.BOSS, 1)
  local2, local3, local4 = GetUnitPos(local1.BOSS)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("幼い魔法使い", "Young Magician　", "Young Magician　", local1.BOSS)
  SetUnitPos(0, local2 + 0.6, local3, local4 + 0.5)
  SetUnitDir(0, 3)
  local2, local3, local4 = GetUnitPos(0)
  SetUnitPos(local1.PARTNER, local2 - 0.2, local3, local4 + 0.2)
  SetUnitDir(local1.PARTNER, 3)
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
  local1.DEMOCAMERA_Z = 0.3
  OnGameFlag(4001)
  OnGameFlag(4004)
  OnGameFlag(4000)
  OnGameFlag(4006)
  OnGameFlag(4007)
  local1.camera = GetCameraDist()
  ChangeCameraDist(130)
  EventCameraMode()
  local2, local3, local4 = GetUnitPos(0)
  SetCameraPos(local2, local3, local4 - 0.2)
  WaitTime(0.5)
  PlayBgm(27)
  SetFieldBgmNo(27)
  Fadein(true, false, 60)
  WaitFade()
  SetMes(0)
  WaitTime(0.5)
  WaitTime(0.4)
  MoveCameraBetween(0, local1.BOSS, 30)
  WaitMoveCamera()
  WaitTime(0.4)
  WaitTime(0.4)
  SetMes(1)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  WaitTime(0.4)
  StartEmotion(local1.BOSS, 10)
  WaitTime(1.2)
  EndEmotion(local1.BOSS)
  WaitTime(0.4)
  SetMes(3)
  WaitTime(0.5)
  WaitTime(0.4)
  StartEmotion(0, 0)
  StartEmotion(local1.PARTNER, 0)
  local2, local3, local4 = GetMidpoint(0, local1.BOSS)
  MoveCamera(25, local2, local3, local4 - local1.DEMOCAMERA_Z)
  WaitMoveCamera()
  WaitTime(0.4)
  WaitTime(0.4)
  EndEmotion(0)
  EndEmotion(local1.PARTNER)
  WaitTime(0.4)
  SetMes(4)
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  SetMes(6)
  WaitTime(0.5)
  SetMes(7)
  WaitTime(0.5)
  SetMes(8)
  WaitTime(0.5)
  SetMes(9)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  WaitTime(0.5)
  Fadein(true, false, 60)
  WaitFade()
  Fadeout(true, false, 0, 60)
  WaitFade()
  WaitTime(0.7)
  Fadein(true, false, 60)
  WaitFade()
  WaitTime(0.4)
  StartEmotion(0, 0)
  StartEmotion(local1.PARTNER, 0)
  WaitTime(0.7)
  EndEmotion(0)
  EndEmotion(local1.PARTNER)
  WaitTime(0.4)
  ShowPersonMessage(10)
  WaitTime(0.4)
  StartEmotion(local1.BOSS, 1)
  WaitTime(1.2)
  EndEmotion(local1.BOSS)
  WaitTime(0.4)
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
  ShowPersonMessage(29)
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
  OffGameFlag(4000)
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  PlacePartyNearHero()
  UnloadMesData()
  Fadein(true, true, 60)
  WaitFade()
end
