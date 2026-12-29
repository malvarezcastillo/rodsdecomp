do
  local local1 = {}
  local local2, local3, local4

  local function PlacePartyNearHero() -- lines 1001-1063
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

  SetBgmVolume(0, 120)
  Fadeout(true, true, 0, 60)
  WaitFade()
  DeleteAllEnemy()
  CharCameraMode(0)
  LoadMesData("s0054i.msg")
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  HideParty(1, true)
  HideParty(2, true)
  if SearchUnitID(20, 58) ~= -1 then
    SetUnitDisp(SearchUnitID(20, 58), false)
  end
  OnGameFlag(4001)
  OnGameFlag(4000)
  local1.VISERUK = LoadUnit(3, 5)
  SetUnitPos(0, 3.877686, 0.5078, -7.9377)
  local2, local3, local4 = GetUnitPos(0)
  SetUnitPos(local1.VISERUK, local2 + 0.3, local3, local4)
  SetUnitDir(0, 1)
  SetUnitDir(local1.VISERUK, 0)
  RegistTalkInfoL("ヴィセルク ", "Viselc　", "Viselc　", local1.VISERUK)

  local function GetMidpoint(unit1, unit2) -- lines 1125-1139
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local1.camera = GetCameraDist()
  ChangeCameraDist(110)
  EventCameraMode()
  local2, local3, local4 = GetMidpoint(0, local1.VISERUK)
  SetCameraPos(local2, local3, local4 - 0.2)
  WaitTime(0.5)
  Fadein(true, false, 60)
  WaitFade()
  OffGameFlag(4004)
  OffGameFlag(4001)
  OffGameFlag(4000)
  OffGameFlag(4006)
  OffGameFlag(4007)
  PlayBgm(5)
  SetFieldBgmNo(5)
  WaitTime(0.5)
  SetMes(0)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(1)
  SetMes(2)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  StartAutoEmotion(0, 5, 1)
  PlaySe(55)
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  SetMes(6)
  WaitTime(0.5)
  SetMes(7)
  WaitTime(0.5)
  StartAutoEmotion(0, 1, 1)
  PlaySe(54)
  WaitTime(0.5)
  SetMes(8)
  WaitTime(0.5)
  SetMes(9)
  WaitTime(0.5)
  SetMes(10)
  WaitTime(0.5)
  StartAutoEmotion(0, 10, 1.5)
  WaitTime(2)
  SetMes(11)
  WaitTime(0.5)
  SetMes(12)
  WaitTime(0.5)
  StartEmotion(0, 10)
  WaitTime(2)
  SetMes(13)
  WaitTime(0.5)
  StartAutoEmotion(local1.VISERUK, 1, 1)
  PlaySe(54)
  WaitTime(0.5)
  SetMes(14)
  WaitTime(0.5)
  EndEmotion(0)
  WaitTime(0.5)
  SetMes(15)
  WaitTime(0.5)
  StartAutoEmotion(local1.VISERUK, 5, 1)
  PlaySe(55)
  WaitTime(2)
  SetMes(16)
  WaitTime(0.5)
  SetMes(17)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  OnGameFlag(1008)
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  HideParty(1, false)
  HideParty(2, false)
  if SearchUnitID(20, 58) ~= -1 then
    SetUnitDisp(SearchUnitID(20, 58), true)
  end
  PlacePartyNearHero()
  UnloadUnit(local1.VISERUK)
  UnloadMesData()
  Fadein(true, true, 60)
  WaitFade()
end
