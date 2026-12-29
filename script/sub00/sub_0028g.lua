Fadeout(true, true, 0, 60)
WaitFade()
DeleteAllEnemy()
do
  local local1 = {}
  local local2, local3, local4

  local function PlacePartyNearHero() -- lines 1002-1064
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

  local function MoveCameraToUnit(unit, duration) -- lines 1069-1073
    local1.a1, local1.b1, local1.c1 = GetUnitPos(unit)
    MoveCamera(duration, local1.a1, local1.b1, local1.c1 + -0.25)
  end

  LoadMesData("s0028g.msg")
  DispExtraCharacter(false)
  SetUnitPos(0, -3.468, 1.0078, -0.229)
  SetUnitDir(0, 6)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  HideParty(1, true)
  HideParty(2, true)
  local1.camera = GetCameraDist()
  ChangeCameraDist(110)
  MoveCameraToUnit(0, 1)
  CharCameraMode(0)
  WaitTime(0.5)
  Fadein(true, false, 60)
  WaitFade()
  SetMes(0)
  WaitTime(0.5)
  MoveUnit(0, -2.953, 1.0078, 0.38, false)
  WaitMoveUnit(0)
  WaitTime(0.7)
  SetUnitDir(0, 0)
  WaitTime(0.7)
  SetUnitDir(0, 1)
  WaitTime(0.7)
  SetMes(1)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  SetUnitPos(0, 2.26, 1.0078, -1.3)
  SetUnitDir(0, 2)
  WaitTime(1)
  Fadein(true, false, 60)
  WaitFrame(30)
  MoveUnit(0, 3, 1.0078, -2.7958, false)
  WaitMoveUnit(0)
  WaitTime(0.7)
  SetUnitDir(0, 3)
  WaitTime(0.7)
  SetUnitDir(0, 2)
  WaitTime(0.7)
  SetMes(2)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  SetUnitPos(0, -0.2685, 1.0078, -0.1994)
  SetUnitDir(0, 3)
  WaitTime(1)
  Fadein(true, false, 60)
  WaitFrame(30)
  MoveUnit(0, -0.9445, 1.0078, -0.9729, false)
  WaitMoveUnit(0)
  WaitTime(0.7)
  SetUnitDir(0, 2)
  WaitTime(0.7)
  SetUnitDir(0, 3)
  WaitTime(0.7)
  SetMes(3)
  WaitTime(0.5)
  StartAutoEmotion(0, 5, 0.8)
  PlaySe(55, 127)
  SetMes(4)
  WaitTime(0.5)
  SetUnitDir(0, 1)
  SetMes(5)
  WaitTime(0.5)
  StartAutoEmotion(0, 36, 1)
  PlaySe(55)
  WaitTime(1)
  SetMes(6)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  HideParty(1, false)
  HideParty(2, false)
  PlacePartyNearHero()
  UnloadMesData()
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  OnGameFlag(581)
  Fadein(true, true, 60)
  WaitFade()
end
