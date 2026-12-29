SetBgmVolume(0, 120)
Fadeout(true, true, 0, 60)
WaitFade()
DeleteAllEnemy()
do
  local local1 = {}

  local function PlacePartyNearHero() -- lines 1011-1073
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

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1075-1087
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.ra, local1.rb, local1.rc + -0.25)
  end

  WaitTime(0.5)
  ChangeMap(26, 1, 0)
  PlayBgm(13)
  LoadMesData("s0030e.msg")
  OnGameFlag(4000)
  DispExtraCharacter(false)
  local local4 = LoadUnit(20, 28)
  local local5 = LoadUnit(20, 8)
  local local6 = LoadUnit(19, 92)
  local local7 = LoadUnit(19, 92)
  local local8 = LoadUnit(19, 92)
  local1.x, local1.y, local1.z = -5.2427, 0.0078, -11.2749
  SetUnitPos(local4, local1.x, local1.y, local1.z)
  SetUnitPos(local5, local1.x + 0.4, local1.y, local1.z)
  SetUnitPos(local6, local1.x - 1.3, local1.y, local1.z + 0.1)
  SetUnitPos(local7, local1.x + 1.6, local1.y, local1.z + 0.1)
  SetUnitPos(local8, local1.x + 0.3, local1.y, local1.z + 1.5)
  SetUnitDir(local4, 1)
  SetUnitDir(local5, 0)
  SetUnitDir(local6, 2)
  SetUnitDir(local7, 3)
  SetUnitDir(local8, 3)
  SetUnitDisp(local6, false)
  SetUnitDisp(local7, false)
  SetUnitDisp(local8, false)
  SetUnitAlpha(local6, 0, 1)
  SetUnitAlpha(local7, 0, 1)
  SetUnitAlpha(local8, 0, 1)
  RegistTalkInfoL("マロン ", "Marlon　", "Marlon　", local4)
  RegistTalkInfoL("ジョシュア ", "Joshua　", "Joshua　", local5)
  HideParty(1, true)
  HideParty(2, true)
  SetEventMoveSpeedRate(local6, 0.8)
  SetEventMoveSpeedRate(local7, 0.8)
  SetEventMoveSpeedRate(local8, 0.8)
  local1.camera = GetCameraDist()
  ChangeCameraDist(120)
  EventCameraMode()
  MoveCameraBetween(local5, local4, 1)
  Fadein(true, false, 60)
  WaitFade()
  StartEmotion(local4, 22)
  SetMes(0)
  WaitTime(0.5)
  StartEmotion(local5, 22)
  SetMes(1)
  WaitTime(0.5)
  EndEmotion(local4)
  EndEmotion(local5)
  WaitTime(1)
  StartAutoEmotion(local4, 0, 1)
  PlaySe(41)
  WaitTime(1)
  SetMes(2)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(local4)
  CreateEffect(local1.x + 0.07, local1.y + 0.25, local1.z + 0.1, 2, 236)
  PlaySe(115, 60)
  WaitTime(1.4)
  SetMes(3)
  WaitTime(0.5)
  StartEmotion(local5, 22)
  SetMes(4)
  WaitTime(0.5)
  EndEmotion(local5)
  SetBgmVolume(0, 120)
  SetUnitDisp(local6, true)
  SetUnitDisp(local7, true)
  SetUnitDisp(local8, true)
  SetUnitAlpha(local6, 1, 1)
  SetUnitAlpha(local7, 1, 1)
  SetUnitAlpha(local8, 1, 1)
  SetUnitPos(local6, local1.x - 1.3, local1.y, local1.z + 0.1)
  SetUnitPos(local7, local1.x + 1.6, local1.y, local1.z + 0.1)
  SetUnitPos(local8, local1.x + 0.3, local1.y, local1.z + 1.5)
  MoveUnit(local6, 1, 0, 0, true)
  MoveUnit(local7, -1, 0, 0, true)
  MoveUnit(local8, 0, 0, -1, true)
  ChangeCameraDist(130, 30)
  WaitFrame(30)
  StartAutoEmotion(local4, 0, 1)
  StartAutoEmotion(local5, 0, 1)
  PlaySe(41)
  WaitMoveUnit(local6)
  WaitFrame(15)
  PlayBgm(27)
  RegistFieldStartScript(27)
  SetMes(5)
  WaitTime(0.5)
  SetMes(6)
  WaitTime(0.5)
  StartEmotion(local4, 15)
  SetMes(7)
  WaitTime(0.5)
  SetBgmVolume(0, 120)
  Fadeout(true, false, 0, 60)
  WaitFade()
  EndEmotion(local4)
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  CharCameraMode(0)
  UnloadMesData()
  OnGameFlag(553)
  OffGameFlag(4000)
  OffGameFlag(4001)
  DispExtraCharacter(true)
  ChangeMap(26, 3, 0)
  SetUnitPos(0, 11.6855, 0.0029, -11.1748)
  HideParty(1, false)
  HideParty(2, false)
  PlacePartyNearHero()
  Fadein(true, true, 60)
  WaitFade()
end
