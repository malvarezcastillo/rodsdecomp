local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.Camera.X0 = -15
MapInfo.Camera.Z0 = -15
MapInfo.Camera.X1 = 15
MapInfo.Camera.Z1 = 1000
local1 = 0
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = -10.26,
  Y = 0.0078,
  Z = -17.14
}
MapInfo.PosNum = local1
if GetGameProgress() == 1000 then
else
  SetFieldBgmNo(-1)
end
