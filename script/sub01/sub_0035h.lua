Fadeout(true, true, 0, 60)
WaitFade()
DeleteAllEnemy()
ClearTalkInfo()
do
  local local1 = {}
  local local2, local3, local4
  LoadMesData("s0035h.msg")

  local function GetMidpoint(unit1, unit2) -- lines 1009-1016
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

  local1.X, local1.Y, local1.Z = GetUnitPos(SearchUnitID(20, 38))
  local1.Z = local1.Z + -0.25
  DispExtraCharacter(false)
  local1.HELPMAN = LoadUnit(20, 38)
  SetUnitPos(local1.HELPMAN, local1.X, local1.Y, local1.Z)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("鉱山員", "Miner　", "Miner　", local1.HELPMAN)
  local2, local3, local4 = GetUnitPos(local1.HELPMAN)
  SetUnitPos(0, local2 - 0.3, local3, local4 + 0.3)
  SetUnitDir(0, 2)
  SetUnitDir(local1.HELPMAN, 0)
  HideParty(1, true)
  HideParty(2, true)
  local1.camera = GetCameraDist()
  ChangeCameraDist(130)
  EventCameraMode()
  local2, local3, local4 = GetMidpoint(0, local1.HELPMAN)
  SetCameraPos(local2, local3, local4 - 0.2)
  WaitTime(0.5)
  Fadein(true, false, 60)
  WaitFade()
  WaitTime(0.5)
  StartEmotion(0, 0)
  PlaySe(41)
  WaitTime(1)
  EndEmotion(0)
  WaitTime(0.2)
  local2, local3, local4 = GetUnitPos(0)
  MoveUnit(0, local2 + 0.1, local3, local4 - 0.1)
  WaitMoveUnit(0)
  WaitTime(0.5)
  SetMes(0)
  WaitTime(0.5)
  local1.X, local1.Y, local1.Z = GetUnitPos(local1.HELPMAN)
  local1.BURU_N = 0
  while 2 > local1.BURU_N do
    local1.cnt = 0
    while local1.cnt < 5 do
      local1.X = local1.X - 0.001
      SetUnitPos(local1.HELPMAN, local1.X, local1.Y, local1.Z)
      WaitTime(0.005)
      local1.cnt = local1.cnt + 1
      DPRINT("left_count", local1.cnt)
    end
    WaitTime(0.02)
    local1.cnt = 0
    while local1.cnt < 5 do
      local1.X = local1.X + 0.001
      SetUnitPos(local1.HELPMAN, local1.X, local1.Y, local1.Z)
      WaitTime(0.005)
      local1.cnt = local1.cnt + 1
      DPRINT("right_count", local1.cnt)
    end
    WaitTime(0.02)
    local1.cnt = 0
    while local1.cnt < 3 do
      local1.X = local1.X - 0.001
      SetUnitPos(local1.HELPMAN, local1.X, local1.Y, local1.Z)
      WaitTime(0.003)
      local1.cnt = local1.cnt + 1
      DPRINT("left_count", local1.cnt)
    end
    WaitTime(0.02)
    local1.cnt = 0
    while local1.cnt < 3 do
      local1.X = local1.X + 0.001
      SetUnitPos(local1.HELPMAN, local1.X, local1.Y, local1.Z)
      WaitTime(0.003)
      local1.cnt = local1.cnt + 1
      DPRINT("right_count", local1.cnt)
    end
    WaitTime(0.02)
    local1.BURU_N = local1.BURU_N + 1
  end
  WaitTime(0.5)
  StartEmotion(local1.HELPMAN, 12)
  WaitTime(1.5)
  EndEmotion(local1.HELPMAN)
  WaitTime(0.7)
  SetMes(1)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  OnGameFlag(744)
  UnloadUnit(local1.HELPMAN)
  UnloadUnit(SearchUnitID(20, 38))
  if CheckGameFlag(743) == true and CheckGameFlag(744) == true and CheckGameFlag(745) == true then
    Fadein(true, false, 60)
    WaitFade()
    RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
    SetMes(4)
    WaitTime(0.5)
    Fadeout(true, false, 0, 60)
    WaitFade()
  end
  DispExtraCharacter(true)
  ClearTalkInfo()
  UnloadMesData()
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  HideParty(1, false)
  HideParty(2, false)
  PlacePartyNearHero()
  Fadein(true, true, 60)
  WaitFade()
end
