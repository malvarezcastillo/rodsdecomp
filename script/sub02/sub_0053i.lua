do
  local local1 = {}

  local function PlacePartyNearHero() -- lines 997-1053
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

  local function GetMidpoint(unit1, unit2) -- lines 1057-1069
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local local4, local5, local6
  Fadeout(true, true, 0, 60)
  WaitFade()
  DeleteAllEnemy()
  local1.camera = GetCameraDist()
  ChangeCameraDist(130, 1)
  EventCameraMode()
  LoadMesData("s0053i.msg")
  local local7 = LoadUnit(19, 53)
  local1.VISERUK = LoadUnit(3, 5)
  SetUnitPos(0, -8.093, 0.0078, -6.89)
  SetUnitDir(0, 3)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ヴィセルク ", "Viselc　", "Viselc　", local1.VISERUK)
  local4, local5, local6 = GetUnitPos(0)
  SetUnitPos(local7, local4 - 0.3, local5, local6 - 0.45)
  SetUnitPos(local1.VISERUK, local4 + 0.2, local5, local6 - 0.2)
  SetCameraPos(local4 - 0.05, local5, local6 - 0.4)
  SetUnitMotion(local7, 8)
  SetUnitFixMotionFlag(local7, false)
  WaitUnitMotion(local7)
  PartyIn(2, GetWorkValue(0))
  HideParty(1, true)
  HideParty(2, true)
  if SearchUnitID(20, 58) ~= -1 then
    SetUnitDisp(SearchUnitID(20, 58), false)
  end
  OnGameFlag(4001)
  OnGameFlag(4000)
  Fadein(true, false, 60)
  WaitFade()
  OffGameFlag(4004)
  OffGameFlag(4006)
  OffGameFlag(4007)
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
  SetMes(5)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  ChangeMap(64, 0, 0)

  local function GetMidpoint2(unit1, unit2) -- lines 1251-1265
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local1.VISERUK = LoadUnit(3, 5)
  local local9 = LoadUnit(19, 53)
  local1.NPC = LoadUnit(20, 48)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ヴィセルク ", "Viselc　", "Viselc　", local1.VISERUK)
  RegistTalkInfoL("怪盗", "Thief　", "Thief　", local9, 80)
  RegistTalkInfoL("騎士団員", "Examiner　", "Examiner　", local1.NPC)
  SetUnitPos(0, -0.25, 0.0078, 0.6)
  SetUnitPos(local1.VISERUK, -0.05, 0.0078, 0.8)
  SetUnitPos(local9, -0.55, 0.0078, 0.6)
  SetUnitPos(local1.NPC, -0.15, 0.0078, 0.3)
  SetUnitMotion(local9, 8)
  SetUnitFixMotionFlag(local9, false)
  SetUnitDir(0, 2)
  SetUnitDir(local1.VISERUK, 3)
  DPRINT("before a setting camera")
  EventCameraMode()
  local4, local5, local6 = GetUnitPos(0)
  SetCameraPos(local4, local5, local6 - 0.3)
  WaitTime(0.5)
  WaitTime(0.5)
  Fadein(true, false, 60)
  WaitFade()
  WaitTime(1)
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
  SetMes(11)
  WaitTime(0.5)
  SetMes(12)
  WaitTime(0.5)
  SetMes(13)
  WaitTime(0.5)
  SetMes(14)
  WaitTime(0.5)
  SetMes(15)
  WaitTime(0.5)
  SetMes(16)
  WaitTime(0.5)
  SetMes(17)
  WaitTime(0.5)
  SetMes(18)
  WaitTime(0.5)
  SetMes(19)
  WaitTime(0.5)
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
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadUnit(local1.VISERUK)
  UnloadUnit(local9)
  UnloadUnit(local1.NPC)
  OnGameFlag(1000)
  SetMainQuestID(44)
  OffGameFlag(4000)
  HideParty(1, false)
  HideParty(2, false)
  if SearchUnitID(20, 58) ~= -1 then
    SetUnitDisp(SearchUnitID(20, 58), true)
  end
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  ChangeCameraDist(local1.camera)
  UnloadUnit(local1.VISERUK)
  UnloadMesData()
  Fadein(true, true, 60)
  WaitFade()
end
