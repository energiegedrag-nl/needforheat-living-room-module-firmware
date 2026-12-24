#include <scd41_task.hpp>

#include <scd41.h>
#include <scheduler.hpp>
#include <secure_upload.hpp>
#include <measurements.hpp>
#include <util/error.hpp>

#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <string>
#include <util/nvs.hpp>

#ifdef M5STACK_COREINK
#include <generic_esp_32.hpp>

namespace
{
	/** Number with a decimal comma, as read in the Netherlands. */
	std::string Decimal(float value, int decimals)
	{
		char text[16];
		snprintf(text, sizeof(text), "%.*f", decimals, value);
		std::string s = text;
		for (auto &c : s)
			if (c == '.')
				c = ',';
		return s;
	}

	/** Overview on the e-ink screen: CO2 large, temperature and humidity below it.
	 *  Same design as the host renderer of the generic firmware (07-status-living-room): the unit after the main value,
	 *  subscript digits in labels, the unit as tile label. Clock, server badge and footer are filled in by DisplayStatus. */
	void ShowOnScreen(uint16_t co2, float temperature, float humidityFraction)
	{
		Screen::Status status;
		status.bigLabel = "CO₂";
		status.bigValue = std::to_string(co2);
		status.bigUnit = "ppm";
		status.tiles = {{"icon:temperature", Decimal(temperature, 1) + "°C"}, {"icon:humidity", Decimal(humidityFraction * 100.0f, 0) + "%"}};
		GenericESP32Firmware::DisplayStatus(status);
	}

	/** Overview of a module without a CO2 sensor: it still measures presence and its battery (the generic firmware adds
	 *  the persons tile). Without an overview the screen stayed at "Opgestart". */
	void ShowNoSensor()
	{
		Screen::Status status;
		status.bigLabel = "CO₂";
		status.bigValue = "geen sensor";
		// That one sensor measures these too.
		status.tiles = {{"icon:temperature", "-"}, {"icon:humidity", "-"}};
		GenericESP32Firmware::DisplayStatus(status);
	}
} // namespace
#endif // M5STACK_COREINK

auto secureUploadQueue = SecureUpload::Queue::GetInstance();

namespace
{
	/**
	 * Send the temperature correction in this round? Once a day and at once when it is another one (new firmware), so an
	 * analyst sees from when it holds. In NVS: on battery the module is off between rounds. True also stores it.
	 */
	bool CorrectionDue(float correction)
	{
		char value[32];
		snprintf(value, sizeof(value), "%ld:%.2f", static_cast<long>(time(nullptr) / (24 * 3600)), correction);
		std::string sent;
		if (NVS::Get("lrm", "tempcor_up", sent) == ESP_OK && sent == value)
			return false;
		NVS::Set("lrm", "tempcor_up", std::string(value));
		return true;
	}
} // namespace

void SCD41Task(void *taskInfo)
{
	auto taskName = Scheduler::GetName(taskInfo).c_str();

	// Add formatters for all the measurements.
	Measurements::Measurement::AddFormatter("co2__ppm", "%u");
	Measurements::Measurement::AddFormatter("temp_in__degC", "%.1f");
	Measurements::Measurement::AddFormatter("temp_in_raw__degC", "%.1f");
	Measurements::Measurement::AddFormatter("temp_in_correction__degC", "%.2f");
	Measurements::Measurement::AddFormatter("rel_humidity__0", "%.3f");

	const bool present = co2_sensor_present(SCD41_ADDR);
	{
		// For the status page of the menu, which can open before a measurement. Written only when it changes.
		std::string stored;
		const std::string value = present ? "1" : "0";
		if (NVS::Get("lrm", "co2sensor", stored) != ESP_OK || stored != value)
			NVS::Set("lrm", "co2sensor", value);
	}
	if (!present)
	{
		ESP_LOGW(taskName, "No CO2 sensor found: no CO2, temperature and humidity in this round.");
#ifdef M5STACK_COREINK
		ShowNoSensor();
#endif // M5STACK_COREINK
		return;
	}

	co2_init(SCD41_ADDR);

	// Do three measurements. We do not save the first two.
	uint16_t scd41Data[3] = {};
	esp_err_t err;
	for (int i = 0; i < 3; i++)
	{
		err = co2_read(SCD41_ADDR, scd41Data);
		if (err != ESP_OK)
		{
			ESP_LOGW(taskName, "The CO2 sensor gave no valid measurement (%s).", esp_err_to_name(err));
			return;
		}
	}

	// Once after a calibration before provisioning: its correction, so it can be traced per device.
	std::string correction, uploaded;
	if (NVS::Get("lrm", "co2cal", correction) == ESP_OK && NVS::Get("lrm", "co2cal_up", uploaded) != ESP_OK)
	{
		Measurements::Measurement::AddFormatter("co2_cal_correction__ppm", "%d");
		Measurements::Measurement calibration("co2_cal_correction__ppm", std::atoi(correction.c_str()));
		secureUploadQueue.AddMeasurement(calibration);
		NVS::Set("lrm", "co2cal_up", std::string("1"));
	}

	Measurements::Measurement co2Concentration("co2__ppm", scd41Data[0]);
	secureUploadQueue.AddMeasurement(co2Concentration);

	// The sensor has subtracted the offset already: temp_in__degC = temp_in_raw__degC + temp_in_correction__degC.
	const float temperature = scd41_temp_raw_to_celsius(scd41Data[1]);
	Measurements::Measurement roomTemp("temp_in__degC", temperature);
	secureUploadQueue.AddMeasurement(roomTemp);
	Measurements::Measurement rawTemp("temp_in_raw__degC", temperature + SCD41_TEMPERATURE_OFFSET_C);
	secureUploadQueue.AddMeasurement(rawTemp);
	if (CorrectionDue(-SCD41_TEMPERATURE_OFFSET_C))
	{
		Measurements::Measurement correction("temp_in_correction__degC", -SCD41_TEMPERATURE_OFFSET_C);
		secureUploadQueue.AddMeasurement(correction);
	}

	Measurements::Measurement relativeHumidity("rel_humidity__0", scd41_rh_raw_to_fraction(scd41Data[2]));
	secureUploadQueue.AddMeasurement(relativeHumidity);

#ifdef M5STACK_COREINK
	ShowOnScreen(scd41Data[0], scd41_temp_raw_to_celsius(scd41Data[1]), scd41_rh_raw_to_fraction(scd41Data[2]));
#endif // M5STACK_COREINK
}
