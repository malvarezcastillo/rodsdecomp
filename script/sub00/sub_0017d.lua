Fadeout(true, true, 0, 60)
WaitFade()
DeleteAllEnemy()
do
  local local1 = {}
  local local2, local3, local4

  local function PlacePartyNearHero() -- lines 1003-1065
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

  LoadMesData("s0017d.msg")
  SetUnitPos(0, 0.6177, 1.5073, -2.1172)
  SetUnitDir(0, 0)
  OnGameFlag(4000)
  OnGameFlag(4001)
  OnGameFlag(4004)
  HideParty(1, true)
  HideParty(2, true)
  local1.camera = GetCameraDist()
  ChangeCameraDist(130)
  WaitCameraDist()
  Fadein(true, false, 60)
  WaitFade()
  MoveUnit(0, -0.0537, 1.5073, -1.8352)
  WaitMoveUnit(0)
  SetMes(0)
  WaitTime(0.5)
  SetUnitDir(0, 1)
  WaitTime(0.5)
  SetUnitDir(0, 3)
  WaitTime(0.5)
  SetUnitDir(0, 0)
  WaitTime(0.5)
  MoveUnit(0, -1.1292, 1.5076, -2.0945)
  WaitMoveUnit(0)
  effID = CreateEffect(-1.3682, 1.5076, -2.0945, 2, 140)
  WaitTime(0.5)
  StartAutoEmotion(0, 0, 1)
  PlaySe(41)
  WaitTime(1)
  SetMes(1)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  AddItem(22, 9, 1)
  PlaySe(4, 127)
  SetMes(3)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  HideParty(1, false)
  HideParty(2, false)
  PlacePartyNearHero()
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  WaitCameraDist()
  UnloadMesData()
  OnGameFlag(526)
  OffGameFlag(4000)
  OffGameFlag(4001)
  OffGameFlag(4004)
  Fadein(true, true, 60)
  WaitFade()
end
