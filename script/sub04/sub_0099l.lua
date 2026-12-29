Fadeout(true, true, 0, 60)
WaitFade()
if GetChrType(1) ~= -1 then
  SetUnitDisp(1, false)
end
if GetChrType(2) ~= -1 then
  SetUnitDisp(2, false)
end
do
  local local1 = {}

  local function MoveCameraToUnit(unit, duration) -- lines 1019-1023
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    MoveCamera(duration, local1.a, local1.b, local1.c + -0.25)
  end

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1027-1039
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.a = (local1.a + local1.aa) / 2
    local1.b = (local1.b + local1.bb) / 2
    local1.c = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.a, local1.b, local1.c + -0.25)
  end

  local function MoveUnitBy(unit, distanceX, distanceZ, frames) -- lines 1043-1073
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    local1.cnt = frames
    while local1.cnt > 0 do
      local1.a = local1.a + distanceX / frames
      local1.c = local1.c + distanceZ / frames
      SetUnitPos(unit, local1.a, local1.b, local1.c)
      WaitFrame(1)
      local1.cnt = local1.cnt - 1
    end
  end

  local function PlacePartyNearHero() -- lines 1079-1141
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

  if SearchUnitID(20, 58) ~= -1 then
    SetUnitDisp(SearchUnitID(20, 58), false)
  end
  DeleteAllEnemy()
  LoadMesData("s0099l.msg")
  local1.BOSS = LoadUnit(19, 74)
  SetUnitScriptFile(local1.BOSS, "/script/sub04/sub_0099h.lbn")
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  OnGameFlag(4001)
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

  local function ShowPersonMessage(number) -- lines 1235-1247
    local1.NUM = number - 1
    local1.PERSON_MES = local1.NUM + local1.PERSON + local1.SEX * 7
    SetMes(local1.PERSON_MES)
    WaitTime(0.5)
  end

  local1.camera = GetCameraDist()
  ChangeCameraDist(130, 1)
  EventCameraMode()
  SetUnitAlpha(local1.BOSS, 0, 0.001)
  WaitTime(0.001)
  local1.x, local1.y, local1.z = 0, 0.0078, 4.5
  SetUnitPos(local1.BOSS, local1.x + 0, local1.y, local1.z + 0 - 0.4)
  SetUnitPos(0, local1.x - 0.2, local1.y, local1.z + 0.6)
  SetUnitPos(local1.PARTNER, local1.x + 0.3, local1.y, local1.z + 0.8)
  SetUnitDir(0, 3)
  SetUnitDir(local1.PARTNER, 1)
  SetCameraPos(local1.x, local1.y, local1.z - 0.25 + 0.6 - 0.7)
  MoveCamera(120, local1.x, local1.y, local1.z - 0.25 + 0.6)
  Fadein(true, false, 60)
  WaitFade()
  WaitMoveCamera()
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(0)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  ShowPersonMessage(4)
  WaitTime(0.5)
  SetMes(18)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(19)
  WaitTime(0.5)
  WaitTime(0.5)
  StopBgm(60)
  SetUnitMotion(local1.PARTNER, 2)
  SetUnitFixMotionFlag(local1.PARTNER, false)
  SetUnitDir(local1.PARTNER, 3)
  MoveCameraToUnit(local1.PARTNER, 10)
  WaitMoveCamera()
  SetMes(20)
  WaitTime(0.2)
  ShowPersonMessage(21)
  local1.x, local1.y, local1.z = GetUnitPos(local1.BOSS)
  MoveCamera(10, local1.x, local1.y, local1.z - 0.25 + 0.3)
  Fadeout(true, false, 1, 1)
  WaitFade()
  SetUnitMotion(local1.BOSS, 7)
  SetUnitFixMotionFlag(local1.BOSS, false)
  ShakeCamera(30, 0.5)
  PlaySe(81)
  Fadein(true, false, 30)
  SetUnitAlpha(local1.BOSS, 1, 0.5)
  SetMesAsync(35)
  SetUnitDir(0, 2)
  SetUnitMotion(0, 7)
  SetUnitFixMotionFlag(0, false)
  MoveUnitBy(0, -0.1, 0.2, 10)
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  WaitMes()
  WaitTime(0.5)
  PlayBgm(27)
  SetFieldBgmNo(27)
  MoveCameraBetween(0, local1.PARTNER, 10)
  WaitMoveCamera()
  WaitTime(0.1)
  SetMes(36)
  WaitTime(0.5)
  MoveCameraToUnit(local1.BOSS, 90)
  WaitTime(0.5)
  SetMes(37)
  WaitTime(0.5)
  SetMes(38)
  WaitTime(0.5)
  ShowPersonMessage(39)
  Fadeout(true, false, 0, 60)
  WaitFade()
  SetUnitMotion(0, 1)
  SetUnitFixMotionFlag(0, false)
  UnloadUnit(local1.PARTNER)
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  CharCameraMode(0)
  UnloadMesData()
  PlacePartyNearHero()
  if SearchUnitID(20, 58) ~= -1 then
    SetUnitDisp(SearchUnitID(20, 58), true)
  end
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
  Fadein(true, true, 60)
  WaitFade()
  OffGameFlag(4000)
end
