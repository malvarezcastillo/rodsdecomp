do
  local local1 = {}

  local function PlacePartyNearHero() -- lines 999-1055
    Pass()
    local1.PT1 = GetChrType(1)
    local1.PT2 = GetChrType(2)
    local1.x, local1.y, local1.z = GetUnitPos(0)
    local1.dir = GetUnitDir(0)
    if local1.dir == 6 then
      local1.dir = 1
    elseif local1.dir == 4 then
      local1.dir = 2
    elseif local1.dir == 7 then
      local1.dir = 0
    elseif local1.dir == 5 then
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

  local function GetMidpoint(unit1, unit2) -- lines 1063-1075
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  Fadeout(true, true, 0, 60)
  WaitFade()
  local1.camera = GetCameraDist()
  ChangeCameraDist(130, 1)
  DeleteAllEnemy()
  local local4, local5, local6
  LoadMesData("s0053h.msg")
  local local7 = LoadUnit(19, 107)
  local1.VISERUK = LoadUnit(3, 5)
  SetUnitPos(0, -8.093, 0.0078, -6.89)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ヴィセルク ", "Viselc　", "Viselc　", local1.VISERUK)
  RegistTalkInfoL("怪盗", "Thief　", "Thief　", local7)
  SetUnitDir(0, 3)
  SetUnitDir(local1.VISERUK, 3)
  SetUnitDir(local7, 3)
  OnGameFlag(4001)
  OnGameFlag(4004)
  OnGameFlag(4000)
  OnGameFlag(4006)
  OnGameFlag(4007)
  local4, local5, local6 = GetUnitPos(0)
  SetUnitPos(local7, local4 - 0.5, local5, local6 - 0.45)
  SetUnitPos(local1.VISERUK, local4 + 0.23, local5, local6 - 0.2)
  SetUnitScriptFile(local7, "/script/sub02/sub_0053i.lbn")
  if GetChrType(1) == 3 then
  else
    local1.HIDE_CHR = GetChrType(1)
    PartyIn(2, local1.HIDE_CHR)
  end
  PartyIn(1, 3)
  HideParty(1, true)
  SetWorkValue(0, GetChrType(2))
  PartyOut(2)
  if SearchUnitID(20, 58) ~= -1 then
    SetUnitDisp(SearchUnitID(20, 58), false)
  end
  CharCameraMode(0)
  EventCameraMode()
  local4, local5, local6 = GetMidpoint(0, local7)
  SetCameraPos(local4, local5, local6 + -0.25)
  WaitMoveCamera()
  WaitTime(1.5)
  Fadein(true, false, 60)
  WaitFade()
  SetMes(0)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  SetUnitDir(local7, 1)
  WaitTime(0.5)
  StartAutoEmotion(local1.VISERUK, 0, 1)
  StartAutoEmotion(0, 0, 1)
  PlaySe(41)
  WaitTime(0.5)
  SetBgmVolume(0, 120)
  SetMes(4)
  WaitTime(0.5)
  PlayBgm(27)
  SetFieldBgmNo(27)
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
  SetMes(10)
  WaitTime(0.5)
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  SetMes(11)
  WaitTime(0.5)
  SetUnitMotion(local1.VISERUK, 2)
  SetUnitFixMotionFlag(local1.VISERUK, false)
  SetMes(12)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadUnit(local1.VISERUK)
  CharCameraMode(0)
  ChangeCameraDist(local1.camera, 1)
  if SearchUnitID(20, 58) ~= -1 then
    SetUnitDisp(SearchUnitID(20, 58), true)
  end
  HideParty(1, false)
  PlacePartyNearHero()
  OnGameFlag(998)
  UnloadMesData()
  Fadein(true, true, 60)
  WaitFade()
  OffGameFlag(4000)
end
