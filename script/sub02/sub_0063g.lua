Fadeout(true, true, 0, 60)
WaitFade()
do
  local local1 = {}
  local local2, local3, local4

  local function PlacePartyNearHero() -- lines 1000-1062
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

  local function TurnToUnit(unit, target) -- lines 1068-1083
    local1.x1, local1.y1, local1.z1 = GetUnitPos(unit)
    local1.x2, local1.y2, local1.z2 = GetUnitPos(target)
    if local1.z1 <= local1.z2 then
      if local1.x1 <= local1.x2 then
        SetUnitDir(unit, 1)
      else
        SetUnitDir(unit, 0)
      end
    elseif local1.x1 <= local1.x2 then
      SetUnitDir(unit, 2)
    else
      SetUnitDir(unit, 3)
    end
  end

  LoadMesData("s0063g.msg")

  local function GetMidpoint(unit1, unit2) -- lines 1094-1101
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  DPRINT("before  setting npc")
  HideParty(1, true)
  HideParty(2, true)
  local1.BOX = LoadUnit(20, 58)
  SetUnitPos(0, 1.7753, 0.0078, -0.7551)
  SetUnitPos(local1.BOX, 2.209, 0.006592, 0.121)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  SetUnitDir(0, 2)
  SetUnitDir(local1.BOX, 3)
  SetUnitDisp(local1.BOX, false)
  SetUnitAlpha(local1.BOX, 0, 0.01)
  DPRINT("before  setting camera")
  local1.camera = GetCameraDist()
  ChangeCameraDist(130)
  CharCameraMode(0)
  WaitTime(0.5)
  Fadein(true, false, 60)
  WaitFade()
  WaitTime(1)
  SetMes(0)
  WaitTime(0.5)
  MoveUnit(0, 1.533, 0.0078, -1.4)
  WaitMoveUnit(0)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  MoveUnit(0, 2, 0.0078, -1.42)
  WaitMoveUnit(0)
  SetUnitDir(0, 2)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  MoveUnit(0, 2.22, 0.0078, -1.15)
  WaitMoveUnit(0)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  MoveUnit(0, 1.97, 0.0078, -0.538)
  WaitMoveUnit(0)
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  MoveUnit(0, 2.109, 0.006592, 0.02099999999999999)
  WaitMoveUnit(0)
  TurnToUnit(0, local1.BOX)
  SetMes(6)
  WaitTime(0.5)
  StartAutoEmotion(0, 0, 1)
  PlaySe(41)
  WaitTime(1)
  SetMes(7)
  WaitTime(0.5)
  SetUnitDisp(local1.BOX, true)
  SetUnitAlpha(local1.BOX, 1, 0.01)
  local2, local3, local4 = GetUnitPos(local1.BOX)
  CreateEffect(local2, local3 - 0.1, local4, 2, 112)
  PlaySe(104)
  SetMes(8)
  WaitTime(0.5)
  PlaySe(44)
  SetUnitMotion(local1.BOX, 14)
  CreateEffect(local2, 0.15, local4 + 0.15, 2, 246)
  SetMes(9)
  WaitTime(0.5)
  SetMes(10)
  WaitTime(0.5)
  SetMes(11)
  WaitTime(0.5)
  SetMes(12)
  WaitTime(0.5)
  StartAutoEmotion(0, 10, 1.5)
  WaitTime(2)
  StartAutoEmotion(0, 5, 0.8)
  PlaySe(55)
  WaitTime(0.8)
  SetMes(15)
  WaitTime(0.5)
  StartAutoEmotion(0, 10, 1.5)
  WaitTime(1.5)
  SetMes(17)
  WaitTime(0.5)
  SetMes(18)
  WaitTime(0.5)
  AddItem(22, 18, 1)
  PlaySe(4, 127)
  SetMes(19)
  WaitTime(0.5)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  OnGameFlag(1224)
  UnloadUnit(local1.BOX)
  UnloadMesData()
  HideParty(1, false)
  HideParty(2, false)
  PlacePartyNearHero()
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  Fadein(true, true, 60)
  WaitFade()
end
