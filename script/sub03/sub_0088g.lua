do
  local local1 = {}
  local local2, local3, local4
  Fadeout(true, true, 0, 60)
  WaitFade()
  DeleteAllEnemy()
  LoadMesData("s0088g.msg")

  local function PlacePartyNearHero() -- lines 1004-1066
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

  local function GetMidpoint(unit1, unit2) -- lines 1070-1077
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  DPRINT("before  setting npc")
  local1.BOX = LoadUnit(20, 58)
  SetUnitPos(0, 3.91, 0.0078, 1.0476)
  SetUnitPos(local1.BOX, 3.857, 0.0078, 1.786)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  SetUnitDir(0, 2)
  SetUnitDir(local1.BOX, 2)
  SetUnitDisp(local1.BOX, false)
  SetUnitAlpha(local1.BOX, 0, 0.01)
  HideParty(1, true)
  HideParty(2, true)
  local1.camera = GetCameraDist()
  ChangeCameraDist(110)
  CharCameraMode(0)
  WaitTime(0.5)
  Fadein(true, false, 60)
  WaitFade()
  WaitTime(1)
  SetMes(0)
  WaitTime(0.5)
  MoveUnit(0, 3.924, 0.0078, 0.5776)
  WaitMoveUnit(0)
  WaitTime(0.5)
  SetUnitDir(0, 2)
  WaitTime(0.5)
  SetUnitDir(0, 3)
  WaitTime(1)
  SetMes(1)
  WaitTime(0.5)
  MoveUnit(0, 4.582, 0.0078, 0.6328)
  WaitMoveUnit(0)
  SetUnitDir(0, 2)
  WaitTime(0.5)
  SetUnitDir(0, 1)
  WaitTime(1)
  SetMes(2)
  WaitTime(0.5)
  MoveUnit(0, 3.957, 0.0078, 1.786)
  WaitMoveUnit(0)
  WaitTime(0.5)
  SetUnitDir(0, 3)
  WaitTime(0.5)
  SetUnitDir(0, 0)
  WaitTime(1)
  SetMes(3)
  WaitTime(0.5)
  SetUnitDisp(local1.BOX, true)
  SetUnitAlpha(local1.BOX, 1, 0.01)
  local1.x, local1.y, local1.z = GetUnitPos(local1.BOX)
  CreateEffect(local1.x, local1.y - 0.1, local1.z, 2, 112)
  PlaySe(104)
  StartAutoEmotion(0, 0, 1)
  PlaySe(41)
  WaitTime(1)
  SetMes(4)
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  StartAutoEmotion(0, 10, 1.5)
  WaitTime(2)
  SetMes(6)
  WaitTime(0.5)
  SetMes(7)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadUnit(local1.BOX)
  OnGameFlag(1803)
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
