if CheckGameFlag(1544) == true and CheckGameFlag(1548) == false then
  OnGameFlag(1548)
end
if CheckGameFlag(1545) == true and CheckGameFlag(1549) == false then
  OnGameFlag(1549)
end
if CheckGameFlag(1546) == true and CheckGameFlag(1550) == false then
  OnGameFlag(1550)
end
if CheckGameFlag(1547) == true and CheckGameFlag(1551) == false then
  OnGameFlag(1551)
end
if CheckGameFlag(1548) == true and CheckGameFlag(1549) == true and CheckGameFlag(1550) == true and CheckGameFlag(1551) == true then
  Fadeout(true, true, 0, 60)
  WaitFade()
  local local1 = {}
  local local2, local3, local4

  local function PlacePartyNearHero() -- lines 1045-1107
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
  WaitFrame(60)
  PlayBgm(13)
  LoadMesData("s0074h.msg")

  local function GetMidpoint(unit1, unit2) -- lines 1125-1139
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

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

  local function ShowPersonMessage(number) -- lines 1191-1203
    local1.NUM = number - 1
    local1.PERSON_MES = local1.NUM + local1.PERSON + local1.SEX * 7
    SetMes(local1.PERSON_MES)
    WaitTime(0.5)
  end

  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  PartyIn(0, 0)
  local2, local3, local4 = GetUnitPos(0)
  if local2 < -6 then
    SetUnitPos(0, -8.9, 0.0078, -7.1)
  elseif local2 > 6 then
    SetUnitPos(0, 9.75, 0.0078, 4.4)
  elseif local4 < 5 then
    SetUnitPos(0, -1.76, 0.0078, 2.75)
  else
    SetUnitPos(0, -1.35, 0.0078, 6.9)
  end
  local2, local3, local4 = GetUnitPos(0)
  SetUnitPos(local1.PARTNER, local2 - 0.3, local3, local4 + 0.3)
  SetUnitDir(0, 0)
  SetUnitDir(local1.PARTNER, 2)
  local1.DEMOCAMERA_Z = 0.25
  if GetChrType(1) ~= -1 then
    SetUnitDisp(1, false)
  end
  if GetChrType(2) ~= -1 then
    SetUnitDisp(2, false)
  end
  OnGameFlag(4001)
  OnGameFlag(4000)
  local1.camera = GetCameraDist()
  ChangeCameraDist(130, 1)
  EventCameraMode()
  local2, local3, local4 = GetMidpoint(0, local1.PARTNER)
  SetCameraPos(local2, local3, local4 - local1.DEMOCAMERA_Z)
  Fadein(true, false, 60)
  WaitFade()
  SetMes(0)
  WaitTime(0.5)
  ShowPersonMessage(1)
  SetMes(15)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadUnit(local1.PARTNER)
  DispExtraCharacter(true)
  ClearTalkInfo()
  UnloadMesData()
  StopBgm(120)
  WaitFrame(60)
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
  StopBgm(60)
  WaitFrame(60)
  PlayBgm(5)
  SetFieldBgmNo(5)
  OffGameFlag(4001)
  OffGameFlag(4000)
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  CharCameraMode(0)
  OnGameFlag(1530)
  PlacePartyNearHero()
end
Fadein(true, true, 60)
WaitFade()
