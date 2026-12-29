Fadeout(true, true, 0, 60)
WaitFade()
do
  local local1 = {}
  local local2, local3, local4

  local function PlacePartyNearHero() -- lines 1005-1067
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

  StopBgm(60)
  PlayBgm(5)
  SetFieldBgmNo(5)
  LoadMesData("s0043h.msg")
  DispExtraCharacter(false)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  SetUnitPos(0, 5.8472, 0.0078, -1.848)
  local2, local3, local4 = GetUnitPos(0)
  SetUnitDir(0, 0)
  SetUnitMotion(0, 1)
  SetUnitFixMotionFlag(0, false)
  SetEventMoveSpeedRate(0, 0.6)
  HideParty(1, true)
  HideParty(2, true)
  local1.camera = GetCameraDist()
  ChangeCameraDist(130, 1)
  EventCameraMode()
  local2, local3, local4 = GetUnitPos(0)
  SetCameraPos(local2, local3, local4 - 0.2)
  WaitTime(0.5)
  OnGameFlag(4001)
  OnGameFlag(4000)
  Fadein(true, false, 60)
  WaitFade()
  SetMes(0)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  ClearTalkInfo()
  DispExtraCharacter(true)
  HideParty(1, false)
  HideParty(2, false)
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  CharCameraMode(0)
  SetUnitMotion(0, 1)
  SetUnitFixMotionFlag(0, false)
  OffGameFlag(4004)
  OffGameFlag(4001)
  OffGameFlag(4000)
  OffGameFlag(4006)
  OffGameFlag(4007)
  OnGameFlag(818)
  UnloadMesData()
  PlacePartyNearHero()
  Fadein(true, true, 60)
  WaitFade()
end
