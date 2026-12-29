Fadeout(true, true, 0, 60)
WaitFade()
DeleteAllEnemy()
LoadMesData("s0030d.msg")
do
  local local1 = {}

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

  local function MoveCameraToUnit(unit, duration) -- lines 1063-1067
    local1.a1, local1.b1, local1.c1 = GetUnitPos(unit)
    MoveCamera(duration, local1.a1, local1.b1, local1.c1 + -0.25)
  end

  SetUnitPos(0, -8.533, 0.0078, 10.9275)
  SetUnitDir(0, 3)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  OnGameFlag(4000)
  OnGameFlag(4001)
  OnGameFlag(4004)
  HideParty(1, true)
  HideParty(2, true)
  local1.camera = GetCameraDist()
  ChangeCameraDist(110)
  MoveCameraToUnit(0, 1)
  CharCameraMode(0)
  Fadein(true, false, 60)
  WaitFade()
  MoveUnit(0, -8.533, 0.0078, 9.2356)
  WaitMoveUnit(0)
  SetUnitDir(0, 2)
  SetMes(0)
  WaitTime(0.5)
  StartAutoEmotion(0, 5, 0.8)
  PlaySe(55)
  WaitTime(0.8)
  SetMes(1)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  UnloadMesData()
  OnGameFlag(552)
  HideParty(1, false)
  HideParty(2, false)
  PlacePartyNearHero()
  OffGameFlag(4000)
  OffGameFlag(4004)
  OffGameFlag(4001)
  Fadein(true, true, 60)
  WaitFade()
end
