local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -14
MapInfo.Camera.Z0 = -14
MapInfo.Camera.X1 = -5
MapInfo.Camera.Z1 = -5
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -4.9,
  Y0 = -2.5,
  Z0 = -10.5,
  X1 = -4.7,
  Y1 = 2.5,
  Z1 = -5.5,
  Action = 0,
  MapType = 16,
  MapNo = 1,
  PosNo = -1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = -11.3,
  Y = 2.0078,
  Z = -11
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 3,
  Y = 1,
  Z = 3
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 5,
  Y = 1,
  Z = 5
}
MapInfo.PosNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = -11.3694,
  Y = 2.0078,
  Z = -10.6885
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -8.0918,
  Y = 0.0078,
  Z = -10.2585
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -11.4661,
  Y = 1.9783,
  Z = -8.8716
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -9.1309,
  Y = 1.5078,
  Z = -7.3145
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -5.6531,
  Y = 0.0078,
  Z = -7.2205
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 63}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 64}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 3
MapInfo.PopTime = 10
if GetGameProgress() >= 200 then
  SetFieldBgmNo(6)
else
  SetFieldBgmNo(-1)
end
